# Code Smell Report — Lab-1 head (branch `pr-1`, commit `a97b2e3`)

**Scope**: `Final_Game.cpp` (476 lines — two-player version added in Lab 1)  
**Skills used**: `detect-code-smells`, `review-accuracy-calibration`  
**Date**: 2026-08-24  
**Instruction**: Report only. No edits made.

This report describes the state of the code **after the Lab-1 PR** which added a second player
(`snake2`, `score2`, arrow-key input, cross-collision). Compare against `lab2_3/audits/main.md`
for the delta.

---

## Summary

| Severity | Count |
|---|---|
| C3 — High confidence | 7 |
| C2 — Medium confidence | 4 |
| C1 — Low / speculative | 2 |
| **Total** | **13** |

*Base (main) had 10 smells. Lab-1 PR introduced 3 new smells and left all 10 untouched.*

---

## Findings — Smells present at main that remain unchanged

### 1. Large Class — `Game` (C3 · HIGH)
**File**: `Final_Game.cpp:109`  
*(Unchanged from main. Severity increased: the class now also manages two snakes and two scores.)*  
The class grew from 12 to 15 methods and from 7 to 9 fields. Rendering, input, spawning, scoring, and platform I/O still coexist.

---

### 2. Long Method — `printBoard()` (C3 · HIGH)
**File**: `Final_Game.cpp:215`  
*(Unchanged from main, now longer.)*  
The method grew to ~70 lines. It now iterates two separate snake bodies with copy-pasted loops (see Smell #11 below).

---

### 3. Primitive Obsession — grid position as `pair<int,int>` (C3 · HIGH)
**File**: `Final_Game.cpp:51`, `Final_Game.cpp:113`, `Final_Game.cpp:115`, `Final_Game.cpp:176`  
*(Unchanged from main.)*  
Still 12+ sites using `pair<int,int>` for board positions with no named type.

---

### 4. Long Method — `showIntro()` (C3 · MEDIUM-HIGH)
**File**: `Final_Game.cpp:406`  
*(Unchanged from main.)*

---

### 5. Switch Statement on Direction enum — `move()` (C3 · MEDIUM)
**File**: `Final_Game.cpp:80`  
*(Unchanged from main.)*

---

### 6. Feature Envy — `printBoard()` reaching into `Snake` internals (C2 · MEDIUM)
**File**: `Final_Game.cpp:233–247`  
*(Unchanged from main; worsened — now reaches into both `snake` and `snake2` bodies.)*

---

### 7. Global Mutable State — symbols and fruits (C2 · LOW-MEDIUM)
**File**: `Final_Game.cpp:35–39`  
*(Unchanged from main.)*

---

## Findings — New smells introduced by Lab-1 PR

### 8. Duplicate Code — parallel snake update blocks in `update()` (C3 · HIGH) ⬅ NEW
**File**: `Final_Game.cpp:307–325`  
**Description**: The `update()` method now contains two near-identical blocks — one for `snake`
and one for `snake2` — that each check for food, call `move()`, increment a score, spawn food,
adjust speed, and spawn obstacles on a modulo condition. The structure of the two blocks is
identical; only the variable names differ (`snake`/`snake2`, `score`/`score2`, `grow`/`grow2`).
This is textbook Duplicate Code. If the food-eating logic changes (e.g., bonus points, sound
effect), it must be changed in two places.  
**Confidence**: C3 — the duplication is structural and mechanical; no context required.  
**Fix**: `refactor-composing-methods` — extract a `processSnakeTick(Snake&, int&)` helper,
or collect snakes into a `vector<Snake>` so a single loop handles both.

---

### 9. Shotgun Surgery — snake count scattered across `Game` (C3 · HIGH) ⬅ NEW (was C2 at main, now C3 because the surgery already happened)
**File**: `Final_Game.cpp:111–112` (fields), `Final_Game.cpp:123` (constructor), `Final_Game.cpp:165–166` (spawnFood), `Final_Game.cpp:181–182` (spawnObstacles), `Final_Game.cpp:229–248` (printBoard), `Final_Game.cpp:284–288` (processInput), `Final_Game.cpp:307–325` (update), `Final_Game.cpp:327–330` (collision check), `Final_Game.cpp:377–379` (restart)  
**Description**: Lab 1 added `snake2` and `score2` as separate fields. Every function that
touched `snake` now has a parallel edit for `snake2`. Counting the sites: constructor (1),
spawnFood (2), spawnObstacles (2), printBoard (2 loops), processInput (2 blocks), update (2
blocks), gameOver (3 sites), restart (2). If a third player were added, all 9+ locations would
need editing again. The count "2" is encoded in the field names, not in any one place.  
**Confidence**: C3 — the surgery has already happened; the evidence is the symmetric `snake2`/`score2` fields throughout.  
**Fix**: `refactor-moving-features` — collect snakes and scores into `vector<Snake>` and `vector<int>`.

---

### 10. Data Clumps — `snake`/`score` and `snake2`/`score2` always appear together (C2 · MEDIUM) ⬅ NEW
**File**: `Final_Game.cpp:111–117`, `Final_Game.cpp:307–330`, `Final_Game.cpp:354–359`  
**Description**: `snake` and `score` travel together in every method — printed together, reset
together, passed to `gameOver()` together. Same for `snake2`/`score2`. This pair is a "Player"
concept that the code never names. The glossary (UBIQUITOUS_LANGUAGE.md) identifies this as
a code drift: the domain has "Player" but the code has scattered fields.  
**Confidence**: C2 — the clump is clear; introducing a `Player` struct would require moderate
restructuring that is not clearly mandated by the current codebase size.  
**Fix**: `refactor-organizing-data` — introduce `struct Player { Snake snake; int score; }`.

---

### 11. Duplicate Code — `printBoard()` iterates two snake bodies with copy-pasted loops (C3 · HIGH) ⬅ NEW
**File**: `Final_Game.cpp:233–247`  
**Description**: After Lab 1, `printBoard()` contains two nearly identical inner loops to
render `snake` body segments (lines 233–238) and `snake2` body segments (lines 240–247). The
only difference is the colour constant (`GREEN` vs `CYAN`) and the variable name. Any change
to how body segments are rendered (e.g., dimming older segments) must be applied twice.  
**Confidence**: C3 — the loops are structurally identical and would immediately diverge if
one were modified without the other.  
**Fix**: `refactor-composing-methods` — extract a `renderSnake(Snake&, string headColor, string bodyColor)` helper.

---

## Smells by category

| Category | Main smells | Lab-1 new smells | Total |
|---|---|---|---|
| Bloaters | Long Method × 2, Large Class × 1 | Duplicate Code × 2 | 7 |
| OO Abusers | Switch Statement × 1, Primitive Obsession × 1 | Data Clumps × 1 | 3 |
| Change Preventers | Shotgun Surgery × 1 (C2→C3) | — | 1 |
| Dispensables | Magic Numbers × 1, Dead Code × 1 | — | 2 |
| Couplers | Feature Envy × 1 | — | 1 |
| **Total** | **10** | **3** | **13** |
