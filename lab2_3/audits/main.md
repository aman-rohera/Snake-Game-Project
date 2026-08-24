# Code Smell Report — `main` branch (commit `479e5f3`)

**Scope**: `Final_Game.cpp` (330 lines at this commit — single-player with obstacles)  
**Skills used**: `detect-code-smells`, `review-accuracy-calibration`  
**Date**: 2026-08-24  
**Instruction**: Report only. No edits made.

---

## Summary

| Severity | Count |
|---|---|
| C3 — High confidence | 5 |
| C2 — Medium confidence | 3 |
| C1 — Low / speculative | 2 |
| **Total** | **10** |

---

## Findings

### 1. Large Class — `Game` (C3 · HIGH)
**File**: `Final_Game.cpp:109`  
**Description**: The `Game` class is responsible for at least five distinct concerns: game state management, collision detection, food/obstacle spawning, console rendering (cursor movement, ANSI codes), and platform-specific I/O (`kbhit`/`getch` on non-Windows). This violates the Single Responsibility Principle. A change to rendering does not require touching game logic, yet both live in the same class.  
**Confidence**: C3 — well-documented anti-pattern; the class has 12 methods and 7 fields doing clearly separable work.  
**Fix**: `refactor-moving-features` — extract a `Renderer` and an `InputHandler`.

---

### 2. Long Method — `printBoard()` (C3 · HIGH)
**File**: `Final_Game.cpp:215`  
**Description**: `printBoard()` is ~60 lines long and does at least four things: iterates the board grid, checks which entity occupies each cell (snake head, snake body, food, obstacle, wall), applies ANSI color codes, and prints the HUD (scores, controls, pause message). A method with four responsibilities is not one method.  
**Confidence**: C3 — exceeds the 20-line heuristic and clearly mixes rendering concerns.  
**Fix**: `refactor-composing-methods` — extract `printCell()`, `printHUD()`.

---

### 3. Primitive Obsession — grid position as `pair<int,int>` (C3 · HIGH)
**File**: `Final_Game.cpp:51`, `Final_Game.cpp:70`, `Final_Game.cpp:113`, `Final_Game.cpp:164`, `Final_Game.cpp:176`  
**Description**: Board positions are represented as raw `pair<int,int>` throughout the codebase — in the snake body deque, food, obstacle list, spawn logic, and collision checks. `pair` is semantically opaque (is `.first` a row or a column?). A named `Position` struct would make intent explicit and prevent row/column transposition bugs.  
**Confidence**: C3 — `pair<int,int>` appears in at least 12 distinct sites; this is a classic Primitive Obsession.  
**Fix**: `refactor-organizing-data` — introduce `struct Position { int row, col; }`.

---

### 4. Long Method — `showIntro()` (C3 · MEDIUM-HIGH)
**File**: `Final_Game.cpp:406`  
**Description**: `showIntro()` is ~25 lines of raw `cout` statements concatenating ANSI escape strings and emoji. It is not structurally complex but it mixes content (what to say) with formatting (which color). Any change to the intro layout requires reading past color constants to find the text.  
**Confidence**: C3 — exceeds 20-line heuristic; style is consistent with the rest of the render path, so this is endemic.  
**Fix**: `refactor-composing-methods` — extract string constants for intro sections.

---

### 5. Switch Statement on Direction enum — `move()` (C3 · MEDIUM)
**File**: `Final_Game.cpp:80`  
**Description**: `move()` uses a `switch` on `Direction` to compute the delta for the next head position. If a new direction were added (e.g., DIAGONAL), this switch would require editing alongside every other switch or `if/else` chain that tests `Direction`. In this codebase Direction is unlikely to change, but the pattern is flagged.  
**Confidence**: C3 — textbook Switch Statement smell, though low practical impact on a 4-value enum in a game.  
**Fix**: `refactor-simplifying-conditionals` — replace with a delta table `map<Direction, pair<int,int>>`.

---

### 6. Shotgun Surgery — snake count scattered across `Game` (C2 · MEDIUM)
**File**: `Final_Game.cpp:111` (field), `Final_Game.cpp:123` (constructor), `Final_Game.cpp:160–166` (spawnFood), `Final_Game.cpp:173–188` (spawnObstacles)  
**Description**: At main, there is only one snake, but the pattern for how snake-count affects the code is already distributed. If a second snake were added (as Lab 1 did), every one of those sites must be edited. The count "1" is implicit, not named.  
**Confidence**: C2 — the surgery would definitely scatter edits across the class; confidence is medium only because at this commit there is literally one snake, so the symptom is not yet visible.  
**Fix**: `refactor-moving-features` — collect snakes into `vector<Snake> snakes`.

---

### 7. Feature Envy — `printBoard()` reaching into `Snake` internals (C2 · MEDIUM)
**File**: `Final_Game.cpp:226–248`  
**Description**: `printBoard()` calls `snake.getHead()`, then iterates `snake.getBody().begin()` directly, rather than asking the snake whether a given cell is occupied. The rendering loop is more interested in `Snake`'s internal deque than in `Game`'s own state.  
**Confidence**: C2 — the getter `getBody()` exists specifically to enable this, so it is semi-intentional; however, any change to snake body storage requires updating `printBoard()`.  
**Fix**: `refactor-moving-features` — add `bool Snake::occupies(pair<int,int>)` and let `printBoard` call that.

---

### 8. Global Mutable State — `FRUITS`, `HEAD`, `BODY`, `WALL`, `OBSTACLE` (C2 · LOW-MEDIUM)
**File**: `Final_Game.cpp:35–39`  
**Description**: `HEAD`, `BODY`, `WALL`, `OBSTACLE`, and `FRUITS` are declared as non-const global `string` / `vector<string>`. They are never mutated in practice, but declaring them as mutable globals is a design smell — any function in any translation unit could change them.  
**Confidence**: C2 — they are not const, but in practice they are never written after initialisation; the risk is low in a single-file project.  
**Fix**: `refactor-organizing-data` — declare as `const`.

---

### 9. Magic Numbers — obstacle counts and speed constants (C1 · LOW)
**File**: `Final_Game.cpp:129` (`spawnObstacles(8)`), `Final_Game.cpp:316` (`obstacles.size() < 25`), `Final_Game.cpp:318` (`350 - score * 10`), `Final_Game.cpp:318` (`60`)  
**Description**: Numeric literals 8, 25, 350, and 60 appear without names. The relationship between them (initial count 8, max 25, speed formula) is not readable without tracing values.  
**Confidence**: C1 — these are configuration parameters in a single-file game; named constants would help but the impact is low.  
**Fix**: `refactor-organizing-data` — extract named constants `INITIAL_OBSTACLES`, `MAX_OBSTACLES`, `INITIAL_SPEED_MS`, `MIN_SPEED_MS`.

---

### 10. Dead Code — Linux `kbhit()` / `getch()` inside `Game` (C1 · LOW)
**File**: `Final_Game.cpp:133–156`  
**Description**: The non-Windows implementations of `kbhit()` and `getch()` are defined as methods of `Game` but are only compiled on non-Windows. On Windows (the primary target), these two methods compile away. They are not domain logic; they are platform shims placed inside the game class.  
**Confidence**: C1 — this is an architectural awkwardness (platform code inside a game class) rather than a bug. The methods work correctly on their target platform.  
**Fix**: `refactor-moving-features` — extract to a free-standing `InputHelper` or use `#ifdef` at the call site only.

---

## Smells by category

| Category | Smells found |
|---|---|
| Bloaters | Long Method × 2, Large Class × 1 |
| OO Abusers | Switch Statement × 1, Primitive Obsession × 1 |
| Change Preventers | Shotgun Surgery × 1 |
| Dispensables | Magic Numbers × 1, Dead Code × 1 |
| Couplers | Feature Envy × 1 |
| Other | Global Mutable State × 1 |
