#pragma once

#include <exception>
#include <string>

class RobotException : public std::exception {
private:
  std::string errorMessage;

public:
  explicit RobotException(const std::string &message);
  const char *what() const noexcept override;

  RobotException(const RobotException &message)
      : errorMessage(message.errorMessage) {}
};

class BatteryLowException : public RobotException {
public:
  explicit BatteryLowException(const std::string &message);
};

class MechanicalFailureException : public RobotException {
public:
  explicit MechanicalFailureException(const std::string &message);
};
class OverheatException : public RobotException {
public:
  explicit OverheatException(const std::string &message);
};