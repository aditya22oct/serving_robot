# serving_robot

A ROS 2 Jazzy system for robots that fetch an item and serve it at a table. It is designed so that the robot can be swapped through configuration.

**Status:** early development. See the [roadmap](docs/roadmap.md) for the design and [progress](docs/progress.md) for the current state.

## Quick start

ROS 2 does not have to be installed. Everything runs in a Docker image of about 6 GB, for Intel and AMD processors.

### 1. Prepare your computer (once)

**Linux:** install [Docker Engine](https://docs.docker.com/engine/install/ubuntu/) with the Compose plugin, and [allow your user to run Docker](https://docs.docker.com/engine/install/linux-postinstall/).

**Windows 10 or 11:**

1. Open PowerShell as administrator, run this, then restart:

   ```powershell
   wsl --install -d Ubuntu-24.04
   ```

2. Open **Ubuntu 24.04** from the Start menu and create your Linux user.
3. Install [Docker Desktop](https://docs.docker.com/desktop/setup/install/windows-install/) and start it.
4. In Docker Desktop, open **Settings > Resources > WSL integration** and turn on **Ubuntu-24.04**.

From here on, run every command in the Ubuntu terminal, not in PowerShell. Keep the repository in your Linux home folder, not under `/mnt/c`, where builds are slow.

### 2. Start

```bash
cd ~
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

### 3. Check that it works

Inside the container:

```bash
ros2 run demo_nodes_cpp talker    # prints "Publishing: 'Hello World: 1'", stop with Ctrl+C
rviz2                             # opens a window
```

On Windows, graphics currently run on the CPU, so RViz and Gazebo are slower than on Linux.

### Commands

| Command | Purpose |
|---|---|
| `./docker/dev.sh` | Open a shell. Run it again for a second terminal |
| `./docker/dev.sh rviz2` | Run one command |
| `./docker/dev.sh pull` | Get the latest image |
| `./docker/dev.sh build` | Build the image locally |
| `./docker/dev.sh root` | Open a root shell, needed to attach `gdb` to a running node |
| `./docker/dev.sh stop` | Stop and remove the container |

### If something fails

| Problem | Fix |
|---|---|
| `docker: command not found` in Ubuntu on Windows | Start Docker Desktop and turn on WSL integration for Ubuntu-24.04 |
| `permission denied` for the Docker socket on Linux | Add your user to the `docker` group, then log out and in |
| No window opens on Windows | Run `wsl --update` and `wsl --shutdown` in PowerShell, then restart Docker Desktop and open Ubuntu again |

## License

MIT
