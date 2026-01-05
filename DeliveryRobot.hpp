#pragma once

#include "Exceptions.hpp"
#include "Robot.hpp"
#include <algorithm>
#include <iostream>

class DeliveryRobot : public Robot {
private:
  int batteryLevel;

public:
  DeliveryRobot(const std::string &name, int initialBatteryLevel);

  void performTask() override;
  void repairBattery(int amount = 50) {
    batteryLevel = std::min(100, batteryLevel + amount);
    std::cout << "DeliveryRobot battery repaired to: " << batteryLevel << "%"
              << std::endl;
  }
};