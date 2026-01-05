#pragma once

#include "DeliveryRobot.hpp"
#include "Exceptions.hpp"
#include "MaintenanceRobot.hpp"
#include "Robot.hpp"
#include "SecurityRobot.hpp"
#include <ctime>
#include <fstream>
#include <iostream>
#include <vector>

class RobotControlCenter {
private:
  std::vector<Robot *> robotCollection;
  void logError(const std::string &errorMessage);

public:
  RobotControlCenter(int capacity);
  void addRobot(Robot *robot);
  void executeAllRobotTasks();
  void repairAllRobots();
  std::vector<Robot *> getRobots() const { return robotCollection; }
};
