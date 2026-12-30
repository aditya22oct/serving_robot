# AGENTS.md

Read these before planning or changing anything:

1. [docs/progress.md](docs/progress.md): where the work stopped and what comes next
2. [docs/roadmap.md](docs/roadmap.md): the plan, design and milestone checklists

## Start of a session

Work happens on more than one machine, so check that this clone is current:

1. Run `git fetch`, then `git status` and `git log --oneline -5`. If the branch is behind and the working tree is clean, run `git pull --ff-only`. If there are local changes or the branches have diverged, stop and ask.
2. Compare the "Current status" section with the code and commits. If they disagree, trust the code and correct the file.
3. Tell the maintainer in a few lines what was done last, what is open and what comes next.

## End of a session

Do this when the maintainer stops, or when an exercise or checklist item is finished:

1. Update "Current status" in `docs/progress.md`, including unfinished work, the branch and the real test result.
2. Add a session log entry. Include what was hard, because the next session builds on it.
3. Update the concepts table. Raise a confidence level only after the maintainer has shown it, not because it was explained.
4. Tick a roadmap item only when it works and its tests pass.
5. Offer to commit and push. Work that is not pushed is invisible on the other machine. Unfinished work goes on a branch, not on `main`.

## Working style

- This is a learning project. Explain the concept, prepare the structure and failing tests, and let the maintainer write the core logic. Do not complete an exercise unless asked.
- Items marked "Exercise" in the roadmap belong to the maintainer. Everything else can be prepared for them.
- Teach debugging along the way: show which tool reveals the problem before giving the fix.
- Follow the roadmap. Discuss a change of direction first, then record it there.

## Environment

- Work inside the development container: `./docker/dev.sh`. The repository is mounted at `/ws`.
- When a package needs a new dependency, add it to both its `package.xml` and `docker/Dockerfile`. Do not rely on packages installed by hand.
- Nothing may depend on one machine: no absolute home paths, user names or local-only files.

## Engineering rules

- Anything that moves the robot or may need cancelling is an action.
- Core packages contain no robot-specific names. Those belong in a robot profile.
- Keep logic in classes without ROS dependencies, and test it with gtest.
- Every wait has a timeout, and every failure returns a clear error code.
- C++ uses Allman braces. Function bodies go in `.cpp` files.

## Publishing rules

- This repository is public. Only open-source dependencies and code written for this project are allowed. Never add proprietary or employer code, names or data.
- Commits use `aditya22oct@gmail.com`. In a new clone, run `git config user.email aditya22oct@gmail.com` before the first commit.
- Use Conventional Commits, without tool attribution trailers.
- Commit and push only when the maintainer asks. Never use `--no-verify`.
