#pragma once

#include <chrono>
#include <string>

#include "serving_mission/mission.hpp"

namespace serving_mission
{

/// Pretends to serve an order. A behavior tree replaces it in the next exercise.
class PlaceholderMission : public Mission
{
public:
  explicit PlaceholderMission(Order order);

  MissionState tick() override;
  void halt() override;
  std::string status() const override;

private:
  Order order_;
  std::chrono::steady_clock::time_point start_;
};

}  // namespace serving_mission
