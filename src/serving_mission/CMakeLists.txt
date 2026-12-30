cmake_minimum_required(VERSION 3.22)
project(serving_mission)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package(ament_cmake REQUIRED)
find_package(generate_parameter_library REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(serving_interfaces REQUIRED)

generate_parameter_library(mission_server_parameters src/mission_server_parameters.yaml)

add_library(${PROJECT_NAME} STATIC
  src/mission_server.cpp
  src/order_catalog.cpp
  src/placeholder_mission.cpp
)
target_include_directories(${PROJECT_NAME} PUBLIC include)
target_link_libraries(${PROJECT_NAME} PUBLIC
  mission_server_parameters
  rclcpp::rclcpp
  rclcpp_action::rclcpp_action
  ${serving_interfaces_TARGETS}
)

add_executable(mission_server src/main.cpp)
target_link_libraries(mission_server PRIVATE ${PROJECT_NAME})

install(TARGETS mission_server DESTINATION lib/${PROJECT_NAME})
install(PROGRAMS scripts/mock_skills.py DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config launch DESTINATION share/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  find_package(launch_testing_ament_cmake REQUIRED)

  ament_add_gtest(test_order_catalog test/test_order_catalog.cpp)
  target_link_libraries(test_order_catalog ${PROJECT_NAME})

  ament_add_gtest(test_mission_server test/test_mission_server.cpp TIMEOUT 120)
  target_link_libraries(test_mission_server ${PROJECT_NAME})

  add_launch_test(test/test_mock_skills.py)
endif()

ament_package()
