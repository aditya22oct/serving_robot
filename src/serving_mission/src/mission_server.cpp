#include "serving_mission/mission_server.hpp"

#include <utility>

namespace serving_mission
{

MissionServer::MissionServer(MissionFactory create_mission, const rclcpp::NodeOptions & options)
: Node("mission_server", options),
  create_mission_(std::move(create_mission)),
  params_(mission_server::ParamListener(get_node_parameters_interface()).get_params()),
  catalog_(params_.items, params_.locations)
{
  using std::placeholders::_1;
  using std::placeholders::_2;
  action_server_ = rclcpp_action::create_server<ServeOrder>(
    this, "serve_order", std::bind(&MissionServer::handleGoal, this, _1, _2),
    std::bind(&MissionServer::handleCancel, this, _1),
    std::bind(&MissionServer::handleAccepted, this, _1));
}

MissionServer::~MissionServer()
{
  // TODO(step 2): wait for the worker thread. Destroying a running std::thread ends the program.
  // TODO(step 3): tell a running order to stop first, so that the wait is short.
}

rclcpp_action::GoalResponse MissionServer::handleGoal(
  const rclcpp_action::GoalUUID & /*uuid*/, std::shared_ptr<const ServeOrder::Goal> /*goal*/)
{
  // TODO(step 1): accept an order only if the catalog contains it.
  // TODO(step 2): reject an order while another one is running.
  return rclcpp_action::GoalResponse::REJECT;
}

rclcpp_action::CancelResponse MissionServer::handleCancel(
  std::shared_ptr<GoalHandle> /*goal_handle*/)
{
  // TODO(step 3): allow the cancel. This only marks the goal, it stops nothing.
  return rclcpp_action::CancelResponse::REJECT;
}

void MissionServer::handleAccepted(std::shared_ptr<GoalHandle> /*goal_handle*/)
{
  // TODO(step 2): run execute() without blocking the executor.
}

void MissionServer::execute(std::shared_ptr<GoalHandle> /*goal_handle*/)
{
  // TODO(step 2): create the mission, then tick it every params_.tick_period_ms until it ends.
  //               Publish its status as feedback and finish the goal with the right outcome.
  // TODO(step 3): on every loop, check whether a cancel was requested or the node is stopping.
}

}  // namespace serving_mission
