#pragma once

#include <string>

class Robot {
protected:
  std::string name;
  int tasksCompleted = 0;

public:
  explicit Robot(const std::string &robotName) : name(robotName) {}
  virtual ~Robot() = default;

  virtual void performTask() = 0; // Pure virtual task interface

  int getTasksCompleted() const { return tasksCompleted; }
  std::string getName() const { return name; }
};
