# serving_robot

A ROS 2 Jazzy system for robots that fetch an item and serve it at a table. It is designed so that the robot can be swapped through configuration.

**Status:** early development. See the [roadmap](docs/roadmap.md) for the design and [progress](docs/progress.md) for the current state.

## Quick start

You need Linux with [Docker Engine](https://docs.docker.com/engine/install/ubuntu/) and the Compose plugin. ROS 2 does not have to be installed.

```bash
git clone https://github.com/aditya22oct/serving_robot.git
cd serving_robot
./docker/dev.sh
```

This downloads the development image the first time and opens a shell in the container. The repository is mounted at `/ws`, so you can edit files on your computer and build in the container:

```bash
colcon build --symlink-install
source install/setup.bash
colcon test && colcon test-result --verbose
```

| Command | Purpose |
|---|---|
| `./docker/dev.sh` | Open a shell. Run it again for a second terminal |
| `./docker/dev.sh rviz2` | Run one command |
| `./docker/dev.sh pull` | Get the latest image |
| `./docker/dev.sh build` | Build the image locally |
| `./docker/dev.sh root` | Open a root shell, needed to attach `gdb` to a running node |
| `./docker/dev.sh stop` | Stop and remove the container |

## License

MIT
