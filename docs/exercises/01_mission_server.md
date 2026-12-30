# Exercise 1: mission action server

Write the server that accepts an order, runs it without blocking and stops when it is canceled.

**You edit:** `mission_server.cpp` and `mission_server.hpp` in `src/serving_mission`. Search for `TODO`.

**You use, but do not change:**

- `OrderCatalog`: knows which items and locations exist
- `Mission`: the work, split into short steps. `tick()` does one step, `halt()` stops the robot and `status()` describes the current step
- `Outcome`: the result codes, in `serving_interfaces/msg/Outcome.msg`

## Build and test

In the container:

```bash
colcon build --symlink-install && source install/setup.bash
./build/serving_mission/test_mission_server --gtest_filter='Step1*'
```

Change `Step1*` to `Step2*` or `Step3*` for the later steps.

## Step 1: accept or reject

In `handleGoal`, accept the order only if `catalog_` contains it.

- The names are `goal->order_name` and `goal->delivery_location`.
- The return values are `rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE` and `REJECT`.

## Step 2: run without blocking

1. Start `execute` in a `std::thread` from `handleAccepted`, and join it in the destructor.
2. In `execute`, create the mission, then tick it every `params_.tick_period_ms` until it ends. Publish its status on every tick.
3. Finish with `succeed` or `abort`, and set `outcome.code`.
4. Reject a second order while one is running.

Think about:

- Two threads read and write the "busy" flag. Which type makes that safe?
- What happens if you assign a new `std::thread` to one that has finished but was never joined?

## Step 3: cancel and shut down

1. Accept the request in `handleCancel`.
2. In the loop, check `goal_handle->is_canceling()`. If it is set, halt the mission and finish with `canceled`.
3. Make the destructor stop a running order quickly.

## Try it live

Terminal 1:

```bash
ros2 launch serving_mission mission.launch.py
```

Terminal 2, where Ctrl+C sends a cancel:

```bash
ros2 action send_goal --feedback /serve_order \
  serving_interfaces/action/ServeFoodBeverage "{order_name: food, delivery_location: table_1}"
```

## When something goes wrong

| Symptom | Look with |
|---|---|
| Is the server there? | `ros2 action list -t` and `ros2 action info /serve_order` |
| The order is rejected | `ros2 param get /mission_server items` |
| It hangs | `./docker/dev.sh root`, then `gdb -p $(pgrep -x mission_server)` and `thread apply all bt` |

**Done when:** all 11 tests pass and Ctrl+C stops a live order.
