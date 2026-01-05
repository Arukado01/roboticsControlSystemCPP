#include "MaintenanceRobot.hpp"

MaintenanceRobot::MaintenanceRobot(const std::string &name,
                                   int initialIntegrity)
    : Robot(name), mechanicalIntegrity(initialIntegrity) {}

void MaintenanceRobot::performTask() {
  if (mechanicalIntegrity < 30) {
    throw MechanicalFailureException(
        "Mechanical integrity too low to perform task.");
  }
  std::cout << "MaintenanceRobot is performing maintenance." << std::endl;
  mechanicalIntegrity -= 15;
  std::cout << "Maintenance done. Mechanical integrity: " << mechanicalIntegrity
            << "%" << std::endl;
  tasksCompleted++;
}
