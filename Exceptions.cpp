#include "Exceptions.hpp"

RobotException::RobotException(const std::string &message)
    : errorMessage(message) {}

const char *RobotException::what() const noexcept {
  return errorMessage.c_str();
}

BatteryLowException::BatteryLowException(const std::string &message)
    : RobotException(message) {}

MechanicalFailureException::MechanicalFailureException(
    const std::string &message)
    : RobotException(message) {}

OverheatException::OverheatException(const std::string &message)
    : RobotException(message) {}
