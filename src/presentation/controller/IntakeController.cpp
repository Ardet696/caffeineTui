#include "IntakeController.h"

IntakeController::IntakeController(IIntakeService& service) : service_(service) {}

void IntakeController::addIntake(const IntakeRequest& request) {
    service_.recordIntake(request);
}

std::size_t IntakeController::deleteIntakes(const std::vector<std::size_t>& indices) {
    return service_.deleteIntakes(indices);
}

void IntakeController::resetAllIntakes() {
    service_.resetAllIntakes();
}

void IntakeController::planNextIntake() {
    service_.planNextIntake();
}

DashboardSnapshot IntakeController::dashboardSnapshot() const {
    return service_.dashboardSnapshot();
}

const std::vector<BeverageOption>& IntakeController::availableBeverages() const {
    return service_.availableBeverages();
}

NotificationBus& IntakeController::notifications() {
    return service_.notifications();
}
