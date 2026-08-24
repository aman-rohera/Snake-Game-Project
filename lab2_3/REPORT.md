# Lab 2_3 — Group A16

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Antigravity IDE (Google DeepMind) — AI coding assistant embedded in VS Code |
| `ubiquitous-language` install route | Paste fallback: SKILL.md content pasted as context into the agent session. No native skill folder mechanism available in Antigravity IDE. |
| `refactoring/` pack install route | Paste fallback: `detect-code-smells/SKILL.md` and `review-accuracy-calibration/SKILL.md` pasted as context into the agent session. |

The paste fallback is the documented route from `skills/README.md`. There is no `/ubiquitous-language` slash-command shortcut, but the instructions were followed in full. This costs no marks per the lab specification.

---

## 2. What I changed in the glossary — [4]

The generated file is at `lab2_3/UBIQUITOUS_LANGUAGE.md`.

Four corrections were made after generation:

1. **Removed "Countdown"** — the tool included it as a domain term because of the `countdown()` function name. It is a function name, not a game concept. The domain does not talk about "the countdown"; players wait for the game to start.

2. **Removed "Cursor"** — flagged by the tool from `resetCursor()`. Terminal cursor management is an implementation detail of the rendering layer, not a domain concept. No player thinks about the cursor.

3. **Added "Player" as an implicit concept** — the tool did not flag this, but it is the most important drift in the codebase. The domain has two players; the code has `snake`/`snake2` and `score`/`score2` fields. The word "Player" appears only in the UI string `"P1:"` (line 268). This gap — concept exists in the world but has no type in the code — is exactly what the glossary is meant to surface.

4. **Corrected "Speed" definition** — the tool defined it as "game speed" with no mention of the inversion. In the code, a *higher* `speed` value means a *slower* game (it is a millisecond delay). The definition was rewritten to state this explicitly and flag it as a rename candidate (`tickDelay`).

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as received) and `lab2_3/audits/lab1-head.md`
(after Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 3 | `Final_Game.cpp:307` (Duplicate Code — parallel update blocks), `Final_Game.cpp:233` (Duplicate Code — parallel printBoard loops), `Final_Game.cpp:111` (Shotgun Surgery escalated C2 to C3) |
| Smells my Lab-1 PR **left untouched** | 10 | `Final_Game.cpp:109` (Large Class), `Final_Game.cpp:215` (Long Method — printBoard), `Final_Game.cpp:51` (Primitive Obsession), `Final_Game.cpp:406` (Long Method — showIntro), `Final_Game.cpp:80` (Switch Statement), `Final_Game.cpp:233` (Feature Envy), `Final_Game.cpp:35` (Global Mutable State), `Final_Game.cpp:129` (Magic Numbers), `Final_Game.cpp:133` (Dead Code), `Final_Game.cpp:117` (Data Clumps score+snake) |
| Smells my Lab-1 PR **removed** | 0 | — |

The third row is zero. The Lab-1 PR added the feature without any structural improvement. Every smell present in `main` survived into `pr-1`, and three new smells arrived with the feature.

---

## 4. Rejected candidates — [6]

At least three things the agent reported that are *not* real findings on this codebase.

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Long Method — `showIntro()` | `Final_Game.cpp:406` | `showIntro()` is 25 lines of sequential `cout` output with exactly one job: print the intro screen. It has no branching, no state mutation, and no sub-tasks. Splitting it would produce several three-line functions with no independent utility. The 20-line heuristic is a threshold not a rule; this method is long but not complex (C1). |
| Switch Statement — `move()` on Direction enum | `Final_Game.cpp:80` | The Direction enum has exactly four values and is part of the game's core contract. It will never gain a fifth value (diagonals would require a different game). Replacing a 4-case switch with a `map<Direction, pair<int,int>>` adds heap allocation and lookup overhead for zero semantic benefit. The smell targets switches that grow as new types are added; this one does not (C1). |
| Dead Code — Linux `kbhit()`/`getch()` in `Game` | `Final_Game.cpp:133` | These methods are only "dead" on Windows where `_kbhit()` from `<conio.h>` is used instead. On Linux they are the live path. Dead Code requires code unreachable on all targets; here it is reachable on half the supported platforms. Filing it as Dead Code misidentifies the smell category — it is Divergent Change, not Dead Code (C1). |

---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

| # | hash | message | date |
|---|---|---|---|
| 1 | 70b9559 | lab2_3: Add ubiquitous language glossary (Part B) | 2026-08-24 |
| 2 | 1398942 | lab2_3: Add code smell report at main branch (Part C) | 2026-08-24 |
| 3 | a670743 | refactor: collect snakes into vector — snake count now in one place | 2026-08-24 |
| 4 | 84cb4c5 | feat: add second player (arrow keys, separate score, cross-collision) | 2026-08-24 |

---

## 6. Two-run measurement table — [4]

| Metric | Run 1 (Lab-1, branch `pr-1`) | Run 2 — commit 4 (feature only) | Run 2 — commit 3 (refactor only) |
|---|---|---|---|
| Lines added | 51 | 27 | 496 |
| Lines deleted | 13 | 31 | 438 |
| Net change | +38 | -4 | +58 |
| Files changed | 1 | 1 | 1 |
| Smells introduced | 3 | 0 | 0 |

Run-1 added 51 lines and deleted 13 (net +38) to deliver the two-player feature with no prior
refactoring. Run-2 commit 4 (the feature alone, on top of the refactored structure) added 27
lines and deleted 31 — the same feature had a net negative line count, because the generic
loops replaced duplicated code rather than extending it.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 fix?**

Commit 3 fixed **Shotgun Surgery** — specifically the pattern where "how many snakes there
are" was written in at least nine separate places in the `Game` class. Before the refactor,
the game had `Snake snake;` as a field and every method that touched a snake had to be
manually updated when a second snake was added. Adding `snake2` in Lab 1 required edits in:
the constructor (`Final_Game.cpp:123`), `spawnFood()` (lines 165-166), `spawnObstacles()`
(lines 181-182), `printBoard()` (two rendering loops), `processInput()` (arrow-key block),
`update()` (duplicate update block), `gameOver()` (three message sites), and `restart()`
(line 379). Nine locations for a change that is conceptually one decision: "there are two
snakes now."

After commit 3, the snake collection is `vector<Snake> snakes`, initialised in one place.
Every method iterates the vector. Adding a snake now means changing exactly one line — the
initialiser — and the rest of the code picks it up automatically.

**Q2. Commit 4 vs Lab-1 diff — same feature, what changed?**

The feature diff shrank significantly in both size and smell count. Lab-1 added 51 lines and
deleted 13 (net +38). Commit 4 added 27 lines and deleted 31 (net -4). The same feature —
a second snake with separate score, separate input, and cross-snake collision detection —
took fewer lines in run 2, and the net effect on file size was slightly negative.

What changed: there is no duplicate update block, no copy-pasted render loop, and no
parallel collision check. The second snake is a second entry in a vector. What did not
change: the `Game` class is still large, `printBoard()` is still a long method, and
`pair<int,int>` is still used for positions. Commit 3 fixed exactly one smell and no more,
which was its stated scope.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Did the Lab-1 assistant suggest restructuring before adding the feature?**

No. Looking back at the Lab-1 session, the assistant went straight to the feature. The first
thing it produced was a second `Snake` field (`Snake snake2;`) and a second `int score2;`.
There was no step where it paused to ask whether the first player's state was structured to
support extension cleanly.

If the prompt had contained "find the code smells first, then implement" or "plan the
structural change before adding the feature," the assistant would have identified the Shotgun
Surgery risk and likely suggested a vector. The missing ingredient was not capability but
instruction. The skill mechanism is how that instruction gets embedded permanently — so the
user does not have to remember to ask for it every session.

**Q4. How do you know commit 3 did not change behaviour?**

Honestly: we do not know with certainty. The verification was manual. After commit 3 we
compiled, launched the game, moved the snake, ate a fruit, hit an obstacle, collided with a
wall, restarted, and quit. The game appeared to behave identically to the main-branch
version.

That is not a proof. The manual test covered the happy path and the obvious failure modes.
It did not test: what happens when the snake fills most of the board and food must be placed
in a heavily constrained space; whether the obstacle-spawning loop terminates for all random
seeds; whether the speed formula produces identical values at identical scores; or whether
restart resets the high score correctly. None of these have automated tests.

To actually know that behaviour was preserved, we would need a test suite that ran against
both commits and compared observable outputs — which this codebase does not have. The honest
answer is: it looked fine in a two-minute manual check, and we cannot say more than that.
