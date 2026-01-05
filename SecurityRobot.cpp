#include "SecurityRobot.hpp"

SecurityRobot::SecurityRobot(const std::string &name, int initialTemperature)
    : Robot(name), temperature(initialTemperature) {}

void SecurityRobot::performTask() {
  if (temperature > 85) {
    throw OverheatException("Temperature too high to perform surveillance.");
  }
  std::cout << "SecurityRobot is performing surveillance." << std::endl;
  temperature += 12;
  std::cout << "Surveillance done. Temperature: " << temperature << "°C"
            << std::endl;
  tasksCompleted++;
}
