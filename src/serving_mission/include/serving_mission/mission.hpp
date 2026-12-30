#pragma once

#include <functional>
#include <memory>
#include <string>

#include "serving_mission/order_catalog.hpp"

namespace serving_mission
{

enum class MissionState
{
  Running,
  Succeeded,
  Failed
};

/// The work behind one order, split into short steps.
/// The mission server does not know what the steps are.
class Mission
{
public:
  virtual ~Mission() = default;

  /// Do one short step and return immediately.
  virtual MissionState tick() = 0;

  /// Stop everything the mission has started. The robot must not keep moving.
  virtual void halt() = 0;

  /// What the mission is doing now, for feedback.
  virtual std::string status() const = 0;
};

using MissionFactory = std::function<std::unique_ptr<Mission>(const Order &)>;

}  // namespace serving_mission
