#pragma once

#include "Exceptions.hpp"
#include "Robot.hpp"
#include <algorithm>
#include <iostream>

class MaintenanceRobot : public Robot {
private:
  int mechanicalIntegrity;

public:
  MaintenanceRobot(const std::string &name, int initialIntegrity);

  void performTask() override;
  void repairIntegrity(int amount = 30) {
    mechanicalIntegrity = std::min(100, mechanicalIntegrity + amount);
    std::cout << "MaintenanceRobot integrity repaired to: "
              << mechanicalIntegrity << "%" << std::endl;
  }
};