#pragma once

#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "serving_interfaces/action/serve_food_beverage.hpp"
#include "serving_mission/mission.hpp"
#include "serving_mission/mission_server_parameters.hpp"
#include "serving_mission/order_catalog.hpp"

namespace serving_mission
{

/// Accepts one order at a time and runs its mission.
class MissionServer : public rclcpp::Node
{
public:
  using ServeOrder = serving_interfaces::action::ServeFoodBeverage;
  using GoalHandle = rclcpp_action::ServerGoalHandle<ServeOrder>;

  explicit MissionServer(
    MissionFactory create_mission, const rclcpp::NodeOptions & options = rclcpp::NodeOptions());
  ~MissionServer() override;

private:
  // The executor calls these three. They must return quickly.
  rclcpp_action::GoalResponse handleGoal(
    const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const ServeOrder::Goal> goal);
  rclcpp_action::CancelResponse handleCancel(std::shared_ptr<GoalHandle> goal_handle);
  void handleAccepted(std::shared_ptr<GoalHandle> goal_handle);

  // Runs one order from start to finish.
  void execute(std::shared_ptr<GoalHandle> goal_handle);

  MissionFactory create_mission_;
  mission_server::Params params_;
  OrderCatalog catalog_;

  // TODO(exercise 1): add the members you need, for example the worker thread.

  // Keep this last: it must be destroyed before the members its callbacks use.
  rclcpp_action::Server<ServeOrder>::SharedPtr action_server_;
};

}  // namespace serving_mission
