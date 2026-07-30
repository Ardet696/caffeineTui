#ifndef CAFFEINETUI_NOTIFICATIONLEVEL_H
#define CAFFEINETUI_NOTIFICATIONLEVEL_H

#include <string>

enum class NotificationLevel {
    Info,
    Error,
};

struct Notification {
    std::string message;
    NotificationLevel level;
};

#endif
