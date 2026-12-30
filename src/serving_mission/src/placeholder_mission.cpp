#include "serving_mission/placeholder_mission.hpp"

#include <utility>

namespace serving_mission
{

namespace
{
constexpr std::chrono::seconds kFetchTime{5};
constexpr std::chrono::seconds kTotalTime{10};
}  // namespace

PlaceholderMission::PlaceholderMission(Order order)
: order_(std::move(order)),
  start_(std::chrono::steady_clock::now())
{
}

MissionState PlaceholderMission::tick()
{
  const auto elapsed = std::chrono::steady_clock::now() - start_;
  return elapsed < kTotalTime ? MissionState::Running : MissionState::Succeeded;
}

void PlaceholderMission::halt()
{
}

std::string PlaceholderMission::status() const
{
  const auto elapsed = std::chrono::steady_clock::now() - start_;
  if (elapsed < kFetchTime)
  {
    return "fetching " + order_.item;
  }
  return "delivering " + order_.item + " to " + order_.location;
}

}  // namespace serving_mission
