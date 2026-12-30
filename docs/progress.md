# Progress

Where the work stands and what happened in each session. The [roadmap](roadmap.md) holds the plan and the checklists.

## Current status

- **Milestone:** 1, mission without a robot
- **Working on:** [exercise 1, mission action server](exercises/01_mission_server.md), step 1 not started
- **Branch:** `feat/mission-server`
- **Tests:** the 9 failing tests in `test_mission_server` are the exercise. Everything else passes.
- **Next step:** implement `handleGoal` in `src/serving_mission/src/mission_server.cpp`
- **Open questions or problems:** the Windows setup in the README has not been tried on a Windows machine yet

## Concepts

Confidence: `new` (explained once), `practised` (used in an exercise), `solid` (can explain it and debug it without help).

| Concept | Confidence | Notes |
|---|---|---|
| Topic, service or action | new | Discussed while choosing the skill interfaces |
| Callbacks and executors | new | Correctly explained why a blocked single-threaded executor delays a cancel |
| Handling a cancel | new | Two parts: keep the executor free, and check for the cancel during the work |

## Session log

Newest first. Copy this template:

```markdown
### YYYY-MM-DD: short title

- **Done:**
- **Learned:**
- **Stuck on:**
- **Next:**
```

### 2026-12-30: design and setup

- **Done:** design and roadmap, repository setup, development image, interfaces, mock skills, and the skeleton and tests for exercise 1
- **Learned:** when to use a topic, service or action; ROS 1 and ROS 2 differences; callbacks, executors and why a cancel can arrive too late
- **Stuck on:** nothing
- **Next:** exercise 1, step 1
