#pragma once

#include "Exceptions.hpp"
#include "Robot.hpp"
#include <algorithm>
#include <iostream>

class SecurityRobot : public Robot {
private:
  int temperature;

public:
  SecurityRobot(const std::string &name, int initialTemperature);

  void performTask() override;
  void repairTemperature(int amount = 15) {
    temperature = std::max(30, temperature - amount);
    std::cout << "SecurityRobot temperature cooled to: " << temperature << "°C"
              << std::endl;
  }
};