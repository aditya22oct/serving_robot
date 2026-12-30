# Development image with the tools and dependencies for every roadmap milestone.
FROM ros:jazzy-ros-base

LABEL org.opencontainers.image.source="https://github.com/aditya22oct/serving_robot"
LABEL org.opencontainers.image.description="Development environment for serving_robot"

# Build, test and debugging tools
RUN apt-get update && apt-get install -y --no-install-recommends \
      bash-completion \
      clang-format \
      clang-tidy \
      gdb \
      less \
      libgl1-mesa-dri \
      liburdfdom-tools \
      mesa-utils \
      nano \
      valgrind \
      x11-utils \
      ros-jazzy-ament-cmake-clang-format \
      ros-jazzy-ament-lint-auto \
      ros-jazzy-ament-lint-common \
      ros-jazzy-demo-nodes-cpp \
      ros-jazzy-launch-testing-ament-cmake \
      ros-jazzy-plotjuggler-ros \
      ros-jazzy-ros2trace \
      ros-jazzy-rosbag2-storage-mcap \
      ros-jazzy-rqt-console \
      ros-jazzy-rqt-graph \
      ros-jazzy-rqt-tf-tree \
      ros-jazzy-rviz2 \
      ros-jazzy-tf2-tools \
      ros-jazzy-tracetools-analysis \
    && rm -rf /var/lib/apt/lists/*

# Mission, simulation, navigation, perception, manipulation and the second robot
RUN apt-get update && apt-get install -y --no-install-recommends \
      ros-jazzy-apriltag-ros \
      ros-jazzy-behaviortree-cpp \
      ros-jazzy-diagnostic-updater \
      ros-jazzy-generate-parameter-library \
      ros-jazzy-gz-ros2-control \
      ros-jazzy-joint-state-publisher-gui \
      ros-jazzy-moveit \
      ros-jazzy-moveit-task-constructor-core \
      ros-jazzy-moveit-task-constructor-visualization \
      ros-jazzy-nav2-behavior-tree \
      ros-jazzy-nav2-bringup \
      ros-jazzy-navigation2 \
      ros-jazzy-ros-gz \
      ros-jazzy-ros2-control \
      ros-jazzy-ros2-controllers \
      ros-jazzy-slam-toolbox \
      ros-jazzy-turtlebot3-manipulation \
      ros-jazzy-xacro \
    && rm -rf /var/lib/apt/lists/*

# The container runs with the host user's ID, which has no account in the image.
# A shared writable home keeps tools that store settings working.
ENV HOME=/home/dev USER=dev
RUN mkdir -p /home/dev && chmod 1777 /home/dev

RUN printf '%s\n' \
      'PS1="[serving_robot] \w\$ "' \
      'source /opt/ros/jazzy/setup.bash' \
      '[ -f /ws/install/setup.bash ] && source /ws/install/setup.bash' \
      'source /usr/share/colcon_argcomplete/hook/colcon-argcomplete.bash 2>/dev/null || true' \
      >> /etc/bash.bashrc

WORKDIR /ws
CMD ["bash"]
