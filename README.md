# 2026-group-03

### Status
[![pipeline status](https://git.chalmers.se/courses/dit638/students/2026-group-03/badges/main/pipeline.svg)](https://git.chalmers.se/courses/dit638/students/2026-group-03/-/commits/main)

## Tools Required
To build this project on a new machine, ensure the following tools are installed:
- Git
- CMake (version 3.16 or higher)
- C++ compiler (g++ or clang++)
- Make

## Cloning and Building the Repository

### Step 1 - Clone the repository
```bash
git clone git@git.chalmers.se:courses/dit638/students/2026-group-03.git
cd 2026-group-03
```

### Step 2 — Create a build directory
```bash
mkdir build
cd build
```

### Step 3 — Configure with CMake
```bash
cmake ..
```

### Step 4 — Build the project
```bash
make
```

### Step 5 — Run the program
```bash
./PrimeChecker
```

---

## Way of Working

### Adding New Features
1. Create a new branch from `main` with a descriptive name:
   ```bash
   git checkout -b feature/your-feature-name
   ```
2. Make your changes with meaningful commits following our commit message style (see below)
3. Push the branch to GitLab:
   ```bash
   git push origin feature/your-feature-name
   ```
4. Open a Merge Request (MR) on GitLab targeting `main`
5. At least one other team member must review and approve the MR
6. After approval, merge into `main` and delete the feature branch

### Fixing Bugs
1. Create a new branch from `main` with a descriptive name:
   ```bash
   git checkout -b fix/short-description-of-bug
   ```
2. Fix the bug and commit with a clear message describing what was wrong and what was fixed
3. Push the branch and open a Merge Request
4. At least one team member reviews the fix before merging into `main`

---

## Commit Message Style

### Structure
```
<type>: <short summary in imperative mood>

<optional body explaining WHY the change was made, wrapped at 72 chars>
```

### Types
- `feat` — a new feature
- `fix` — a bug fix
- `docs` — documentation changes
- `refactor` — code restructuring without changing behaviour
- `test` — adding or updating tests
- `chore` — maintenance tasks

### Examples
```
feat: add primality check for even numbers

fix: correct off-by-one error in prime loop

docs: update README with build instructions
```

### Rules
- Use the imperative mood: "add" not "added" or "adds"
- Do not end the subject line with a period
- Capitalize the first letter of the subject
- Keep the subject line under 50 characters
- Separate subject from body with a blank line if body is needed