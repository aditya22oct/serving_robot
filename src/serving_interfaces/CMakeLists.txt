cmake_minimum_required(VERSION 3.22)
project(serving_interfaces)

find_package(ament_cmake REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  msg/Outcome.msg
  action/AlignToTarget.action
  action/DetectObject.action
  action/HandOver.action
  action/PickObject.action
  action/ServeFoodBeverage.action
  DEPENDENCIES geometry_msgs
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()
