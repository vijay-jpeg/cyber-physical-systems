# AGENTS.md

This file is meant to help AI agents understand how our repository is structured and how we work as a team. We are a group of 4 students in the course DIT637 at Chalmers University of Technology.

---

## Project Overview

We are building a C++ project using CMake as our build system. The project is based on the PrimeChecker example introduced in the course lectures. The idea is to check whether a given number is a prime number or not.

The code is split into:
- A main entry point (`helloworld.cpp`) that takes a number as input and prints whether it is prime
- A `PrimeChecker` class (`PrimeChecker.hpp` and `PrimeChecker.cpp`) that contains the logic
- Unit tests (`TestPrimeChecker.cpp`) written using the Catch2 testing framework

---

## Repository Structure

```
2026-group-03/
├── README.md                # How to clone, build, and our way of working
├── LICENSE                  # MIT License
├── AGENTS.md                # This file
└── code-of-conduct.md       # How we work together as a team
```

---

## How to Build

Make sure you have the following tools installed: `git`, `cmake`, `g++` (or `clang++`), and `make`.

```bash
# Clone the repository
git clone git@git.chalmers.se:courses/dit638/students/2026-group-03.git
cd 2026-group-03

# Build the project
mkdir build
cd build
cmake ..
make

# Run the program (example: check if 7 is prime)
./helloworld 7

# Run the tests
make test
```

---

## Branching Strategy

We never commit directly to `main`. All our work goes through feature or fix branches and gets merged via a Merge Request on GitLab. At least one team member has to review and approve the MR before it gets merged.

Branch naming:
- New features: `feature/short-description`
- Bug fixes: `fix/short-description`

After merging, we delete the branch to keep things clean.

---

## Commit Message Convention

We agreed to follow the commit message style described at https://chris.beams.io/posts/git-commit/

Structure:
```
<type>: <short summary in imperative mood (max 50 chars)>

<optional body explaining WHY the change was made, wrapped at 72 chars>
```

Types we use:
- `feat` — adding a new feature
- `fix` — fixing a bug
- `docs` — changes to documentation only
- `refactor` — restructuring code without changing behaviour
- `test` — adding or updating tests
- `chore` — maintenance or tooling changes

Rules:
- Write in imperative mood: "add" not "added" or "adds"
- Capitalize the first letter
- No period at the end of the subject line
- Keep the subject under 50 characters
- If needed, add a blank line then a body explaining why

Examples:
```
feat: add primality check for even numbers
fix: correct off-by-one error in prime loop
docs: update README with build instructions
test: add test case for isPrime with input 9
refactor: extract isPrime into separate class
```

---

## Code Review Guidelines

When reviewing a Merge Request, we check:
- Does the code compile and run without errors?
- Do all tests pass?
- Are commit messages following our agreed convention?
- Is the logic correct and easy to understand?
- Are there any edge cases that aren't handled?
- Is the code style consistent with the rest of the project?

---

## What Agents Should NOT Do

- Do not commit directly to `main`
- Do not merge a Merge Request without at least one approval from a team member
- Do not introduce new dependencies without updating the README
- Do not skip running the tests before committing