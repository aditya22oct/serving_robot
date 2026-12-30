#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "serving_mission/mission_server.hpp"
#include "serving_mission/placeholder_mission.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  const auto create_mission = [](const serving_mission::Order & order)
  { return std::make_unique<serving_mission::PlaceholderMission>(order); };

  rclcpp::spin(std::make_shared<serving_mission::MissionServer>(create_mission));
  rclcpp::shutdown();
  return 0;
}
