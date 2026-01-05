#include "DeliveryRobot.hpp"
#include "Exceptions.hpp"
#include "MaintenanceRobot.hpp"
#include "Robot.hpp"
#include "RobotControlCenter.hpp"
#include "SecurityRobot.hpp"

int main() {
  try {
    RobotControlCenter controlCenter(5);

    Robot *robot1 = new DeliveryRobot("DeliveryBot1", 50);
    Robot *robot2 = new DeliveryRobot("DeliveryBot2", 10);
    Robot *robot3 = new MaintenanceRobot("MaintenanceBot1", 80);
    Robot *robot4 = new MaintenanceRobot("MaintenanceBot2", 20);
    Robot *robot5 = new SecurityRobot("SecurityBot1", 75);

    controlCenter.addRobot(robot1);
    controlCenter.addRobot(robot2);
    controlCenter.addRobot(robot3);
    controlCenter.addRobot(robot4);
    controlCenter.addRobot(robot5);

    try {
      controlCenter.executeAllRobotTasks();
    } catch (const std::exception &) {
      std::cout << "Unexpected error: shutting down factory." << std::endl;
      std::cout << "Program finished." << std::endl;

      return 0;
    }

    std::cout << "\n=== Task Completion Summary (Round 1) ===" << std::endl;
    for (Robot *robot : controlCenter.getRobots()) {
      std::cout << robot->getName() << ": " << robot->getTasksCompleted()
                << " tasks completed" << std::endl;
    }

    // Repair all robots
    controlCenter.repairAllRobots();

    // Execute tasks again after repair
    std::cout << "\n=== Executing Tasks Again (After Repair) ===" << std::endl;
    try {
      controlCenter.executeAllRobotTasks();
    } catch (const std::exception &) {
      std::cout
          << "Unexpected error during second round: shutting down factory."
          << std::endl;
      std::cout << "Program finished." << std::endl;

      return 0;
    }

    std::cout << "\n=== Task Completion Summary (Round 2) ===" << std::endl;
    for (Robot *robot : controlCenter.getRobots()) {
      std::cout << robot->getName() << ": " << robot->getTasksCompleted()
                << " tasks completed" << std::endl;
    }

  } catch (const RobotException &e) {
    std::cerr << "Failed to initialize RobotControlCenter: " << e.what()
              << std::endl;
    return 1;
  }
  return 0;
}
