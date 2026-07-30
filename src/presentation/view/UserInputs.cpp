#include "UserInputs.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>
#include <cctype>
#include <chrono>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "presentation/Palette.h"
#include "business/dto/BeverageOption.h"

using namespace ftxui;

namespace {

enum class InputMode { Command, SelectBeverage, ShotCount, Volume, Hour, DeleteIndex, Settings };
enum class SettingsStep { Menu, ToggleBeverage, TrackingPeriod, ConfirmReset };

constexpr std::string_view CMD_ADD_INTAKE = "add intake";
constexpr std::string_view CMD_PLAN_INTAKE = "plan intake";
constexpr std::string_view CMD_DELETE_INTAKE = "delete intake";
constexpr std::string_view CMD_SETTINGS = "settings";
constexpr std::string_view CMD_HELP = "help";

enum class MsgType { System, User, Data, Error };

struct ChatMessage {
    std::string text;
    MsgType type;
    std::chrono::steady_clock::time_point timestamp;
};

std::string modeLabel(InputMode m) {
    switch (m) {
        case InputMode::SelectBeverage: return "beverage select";
        case InputMode::ShotCount:      return "shot count";
        case InputMode::Volume:         return "volume";
        case InputMode::Hour:           return "hour";
        case InputMode::DeleteIndex:    return "delete";
        case InputMode::Settings:       return "settings";
        default: return "";
    }
}

std::string beverageMenu(const std::vector<BeverageOption>& options) {
    std::string menu = "Select beverage: ";
    for (std::size_t i = 0; i < options.size(); ++i) {
        if (i > 0) menu += ", ";
        menu += "[" + std::to_string(i + 1) + "] " + options[i].label;
    }
    menu += " (Esc to cancel)";
    return menu;
}

std::optional<long long> parsePositiveInt(const std::string& text) {
    if (text.empty()) return std::nullopt;
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return std::nullopt;
    }
    return std::stoll(text);
}

std::vector<std::string> splitComma(const std::string& text) {
    std::vector<std::string> parts;
    std::string current;
    for (char c : text) {
        if (c == ',') {
            parts.push_back(current);
            current.clear();
        } else if (!std::isspace(static_cast<unsigned char>(c))) {
            current += c;
        }
    }
    if (!current.empty()) parts.push_back(current);
    return parts;
}

}

UserInputs::UserInputs(IntakeController& controller, IConfigService& config)
    : controller(controller), config(config)
{
    auto input_content = std::make_shared<std::string>();
    auto mode = std::make_shared<InputMode>(InputMode::Command);
    auto settingsStep = std::make_shared<SettingsStep>(SettingsStep::Menu);
    auto chatLog = std::make_shared<std::deque<ChatMessage>>();
    chatLog->push_back({"Type 'help' for commands", MsgType::System, std::chrono::steady_clock::now()});

    auto addMsg = [chatLog](const std::string& msg, MsgType type) {
        chatLog->push_back({msg, type, std::chrono::steady_clock::now()});
        while (chatLog->size() > 8) chatLog->pop_front();
    };

    auto input_option = InputOption();
    input_option.placeholder = "enter command...";
    auto input = Input(input_content.get(), "", input_option);

    auto* pending = &pendingIntake;
    IConfigService* configPtr = &config;

    auto component = CatchEvent(input, [=, &controller](Event event) mutable {
        if (event == Event::Escape && *mode != InputMode::Command) {
            addMsg("Cancelled " + modeLabel(*mode), MsgType::System);
            *mode = InputMode::Command;
            *settingsStep = SettingsStep::Menu;
            input_content->clear();
            return true;
        }

        if (event == Event::Return && !input_content->empty()) {
            const std::string entered = *input_content;

            if (*mode == InputMode::Command) {
                addMsg(entered, MsgType::User);

                if (entered == CMD_ADD_INTAKE) {
                    *mode = InputMode::SelectBeverage;
                    addMsg(beverageMenu(controller.availableBeverages()), MsgType::Data);
                } else if (entered == CMD_PLAN_INTAKE) {
                    controller.planNextIntake();
                } else if (entered == CMD_DELETE_INTAKE) {
                    const auto today = controller.dashboardSnapshot().recentIntakes;
                    if (today.empty()) {
                        addMsg("No intakes recorded today", MsgType::Error);
                    } else {
                        for (const auto& row : today) {
                            addMsg("[" + std::to_string(row.index) + "] " + row.beverageLabel
                                       + " " + row.formattedTime + " " + std::to_string(row.volumeMl) + "ml",
                                   MsgType::Data);
                        }
                        addMsg("Enter index(es) to delete, e.g. 1,3,4 (Esc to cancel)", MsgType::Data);
                        *mode = InputMode::DeleteIndex;
                    }
                } else if (entered == CMD_SETTINGS) {
                    *mode = InputMode::Settings;
                    *settingsStep = SettingsStep::Menu;
                    addMsg("[1] Reset all data  [2] Toggle beverage visibility  [3] Set tracking period (Esc to cancel)",
                           MsgType::Data);
                } else if (entered == CMD_HELP) {
                    addMsg("add intake, delete intake, plan intake, settings", MsgType::System);
                } else {
                    addMsg("Unknown command: " + entered, MsgType::Error);
                }
            }
            else if (*mode == InputMode::SelectBeverage) {
                addMsg(entered, MsgType::User);
                const auto& options = controller.availableBeverages();
                const auto idx = parsePositiveInt(entered);
                if (!idx || *idx < 1 || *idx > static_cast<long long>(options.size())) {
                    addMsg("Invalid selection", MsgType::Error);
                } else {
                    const auto& option = options[static_cast<std::size_t>(*idx) - 1];
                    pending->kind = option.kind;
                    if (option.requiresShotCount) {
                        *mode = InputMode::ShotCount;
                        addMsg("Enter shot count (Esc to cancel)", MsgType::Data);
                    } else {
                        pending->shotCount = 1;
                        *mode = InputMode::Volume;
                        addMsg("Enter volume in ml (Esc to cancel)", MsgType::Data);
                    }
                }
            }
            else if (*mode == InputMode::ShotCount) {
                addMsg(entered, MsgType::User);
                const auto value = parsePositiveInt(entered);
                if (!value || *value < 1 || *value > 20) {
                    addMsg("Shot count must be between 1 and 20", MsgType::Error);
                } else {
                    pending->shotCount = static_cast<std::uint8_t>(*value);
                    *mode = InputMode::Volume;
                    addMsg("Enter volume in ml (Esc to cancel)", MsgType::Data);
                }
            }
            else if (*mode == InputMode::Volume) {
                addMsg(entered, MsgType::User);
                const auto value = parsePositiveInt(entered);
                if (!value || *value <= 0) {
                    addMsg("Volume must be greater than 0", MsgType::Error);
                } else {
                    pending->volumeMl = static_cast<std::uint32_t>(*value);
                    *mode = InputMode::Hour;
                    addMsg("Enter hour 0-23 (Esc to cancel)", MsgType::Data);
                }
            }
            else if (*mode == InputMode::Hour) {
                addMsg(entered, MsgType::User);
                const auto value = parsePositiveInt(entered);
                if (!value || *value < 0 || *value > 23) {
                    addMsg("Hour must be between 0 and 23", MsgType::Error);
                } else {
                    pending->hour = static_cast<int>(*value);
                    controller.addIntake(*pending);
                    *pending = IntakeRequest{};
                    *mode = InputMode::Command;
                }
            }
            else if (*mode == InputMode::DeleteIndex) {
                addMsg(entered, MsgType::User);
                std::vector<std::size_t> indices;
                for (const auto& token : splitComma(entered)) {
                    if (const auto value = parsePositiveInt(token)) {
                        indices.push_back(static_cast<std::size_t>(*value));
                    }
                }
                controller.deleteIntakes(indices);
                *mode = InputMode::Command;
            }
            else if (*mode == InputMode::Settings) {
                addMsg(entered, MsgType::User);

                if (*settingsStep == SettingsStep::Menu) {
                    if (entered == "1") {
                        *settingsStep = SettingsStep::ConfirmReset;
                        addMsg("Type 'yes' to erase ALL intake data (Esc to cancel)", MsgType::Data);
                    } else if (entered == "2") {
                        *settingsStep = SettingsStep::ToggleBeverage;
                        const auto& options = controller.availableBeverages();
                        for (std::size_t i = 0; i < options.size(); ++i) {
                            const bool visible = configPtr->isBeverageVisible(options[i].kind);
                            addMsg("[" + std::to_string(i + 1) + "] " + options[i].label
                                       + (visible ? " (visible)" : " (hidden)"), MsgType::Data);
                        }
                        addMsg("Enter number to toggle (Esc to cancel)", MsgType::Data);
                    } else if (entered == "3") {
                        *settingsStep = SettingsStep::TrackingPeriod;
                        const auto current = configPtr->getTrackingPeriod();
                        addMsg("[1] Daily [2] Weekly (current: "
                                   + std::string(current == TrackingPeriod::Daily ? "Daily" : "Weekly") + ")",
                               MsgType::Data);
                    } else {
                        addMsg("Invalid option", MsgType::Error);
                    }
                }
                else if (*settingsStep == SettingsStep::ConfirmReset) {
                    if (entered == "yes") {
                        controller.resetAllIntakes();
                    } else {
                        addMsg("Reset cancelled", MsgType::System);
                    }
                    *mode = InputMode::Command;
                    *settingsStep = SettingsStep::Menu;
                }
                else if (*settingsStep == SettingsStep::ToggleBeverage) {
                    const auto& options = controller.availableBeverages();
                    const auto idx = parsePositiveInt(entered);
                    if (!idx || *idx < 1 || *idx > static_cast<long long>(options.size())) {
                        addMsg("Invalid selection", MsgType::Error);
                    } else {
                        const auto& option = options[static_cast<std::size_t>(*idx) - 1];
                        const bool nowVisible = !configPtr->isBeverageVisible(option.kind);
                        configPtr->setBeverageVisible(option.kind, nowVisible);
                        addMsg(option.label + (nowVisible ? " is now visible" : " is now hidden"), MsgType::System);
                        *mode = InputMode::Command;
                        *settingsStep = SettingsStep::Menu;
                    }
                }
                else if (*settingsStep == SettingsStep::TrackingPeriod) {
                    if (entered == "1") {
                        configPtr->setTrackingPeriod(TrackingPeriod::Daily);
                        addMsg("Tracking period set to Daily", MsgType::System);
                        *mode = InputMode::Command;
                        *settingsStep = SettingsStep::Menu;
                    } else if (entered == "2") {
                        configPtr->setTrackingPeriod(TrackingPeriod::Weekly);
                        addMsg("Tracking period set to Weekly", MsgType::System);
                        *mode = InputMode::Command;
                        *settingsStep = SettingsStep::Menu;
                    } else {
                        addMsg("Invalid option", MsgType::Error);
                    }
                }
            }

            input_content->clear();
            return true;
        }
        return false;
    });

    this->component = Renderer(component, [component, chatLog, &controller] {
        for (auto& n : controller.notifications().drain()) {
            MsgType type = (n.level == NotificationLevel::Error) ? MsgType::Error : MsgType::System;
            chatLog->push_back({std::move(n.message), type, std::chrono::steady_clock::now()});
            while (chatLog->size() > 8) chatLog->pop_front();
        }

        const auto now = std::chrono::steady_clock::now();
        while (chatLog->size() > 1) {
            auto& front = chatLog->front();
            auto age = std::chrono::duration_cast<std::chrono::milliseconds>(now - front.timestamp).count();
            long limit = (front.type == MsgType::User) ? 2000 : 6000;
            if (age > limit) chatLog->pop_front(); else break;
        }

        const auto& gradient = Palette::gradientPalette();
        Color dotColor = gradient.size() > 4 ? gradient[4] : Color::White;
        Color userDotColor = gradient.size() > 8 ? gradient[8] : Color::GrayLight;
        auto title_el = hbox({
            text(" INPUT CLI ") | color(ftxui::Color::RGB(100,  65,  35)) | bold ,
        });

        Elements chatElements;
        for (const auto& msg : *chatLog) {
            if (msg.type == MsgType::Error) {
                chatElements.push_back(
                    hbox({text(" x ") | color(Color::Red), text(msg.text) | color(Color::Red)}));
            } else if (msg.type == MsgType::System || msg.type == MsgType::Data) {
                chatElements.push_back(hbox({text(" > ") | color(dotColor), text(msg.text) | dim}));
            } else {
                chatElements.push_back(hbox({text(" $ ") | color(userDotColor), text(msg.text)}));
            }
        }
        while (static_cast<int>(chatElements.size()) < 6) chatElements.push_back(text(""));

        return vbox(Elements{

            vbox(std::move(chatElements)) | flex,
            hbox({
                component->Render() | border | size(WIDTH, EQUAL, 60),
                filler() | flex,
            }),
        }) ;
    });
}
