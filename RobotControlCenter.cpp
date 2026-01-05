#include "RobotControlCenter.hpp"
#include "Exceptions.hpp"

RobotControlCenter::RobotControlCenter(int capacity) {
  if (capacity < 0) {
    throw RobotException("Capacity must be positive.");
  }
  std::cout << "RobotControlCenter initialized with capacity: " << capacity
            << std::endl;
}

void RobotControlCenter::addRobot(Robot *robot) {
  robotCollection.push_back(robot);
}

void RobotControlCenter::logError(const std::string &errorMessage) {
  std::cerr << "[ERROR] " << errorMessage << std::endl;

  std::ofstream errorFile("error_log.txt", std::ios::app);
  if (errorFile.is_open()) {
    time_t now = time(0);
    char *dt = ctime(&now);

    errorFile << "[" << dt << "] ERROR: " << errorMessage << std::endl;
    errorFile.close();
  }
}

void RobotControlCenter::executeAllRobotTasks() {

  try {
    for (Robot *robot : robotCollection) {
      robot->performTask();
    }
  } catch (const BatteryLowException &e) {
    logError(e.what());
  } catch (const MechanicalFailureException &e) {
    logError(e.what());
  } catch (const OverheatException &e) {
    logError(e.what());
  } catch (const RobotException &e) {
    logError(e.what());
  } catch (...) {
    logError("Unknown robot error");
    throw;
  }
}
void RobotControlCenter::repairAllRobots() {
  std::cout << "\n=== Repairing All Robots ===" << std::endl;
  for (Robot *robot : robotCollection) {
    if (auto delivery = dynamic_cast<DeliveryRobot *>(robot)) {
      delivery->repairBattery();
    } else if (auto maintenance = dynamic_cast<MaintenanceRobot *>(robot)) {
      maintenance->repairIntegrity();
    } else if (auto security = dynamic_cast<SecurityRobot *>(robot)) {
      security->repairTemperature();
    }
  }
}