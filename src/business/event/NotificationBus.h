#ifndef CAFFEINETUI_NOTIFICATIONBUS_H
#define CAFFEINETUI_NOTIFICATIONBUS_H

#include <vector>
#include "NotificationLevel.h"

// Lets the business layer surface feedback (errors, confirmations) to whichever
// view is currently rendering, without either side knowing about the other.
class NotificationBus {
public:
    void push(std::string message, NotificationLevel level = NotificationLevel::Info) {
        pending_.push_back({std::move(message), level});
    }

    std::vector<Notification> drain() {
        std::vector<Notification> out;
        out.swap(pending_);
        return out;
    }

private:
    std::vector<Notification> pending_;
};

#endif