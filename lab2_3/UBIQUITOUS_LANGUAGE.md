# Ubiquitous Language — Snake Game

Generated from: `Final_Game.cpp` (commit `479e5f3`, main branch)  
Reviewed and edited by: Jeet Mistry  
Date: 2026-08-24

---

## Glossary

| Term | Definition | Aliases to avoid | In code (`file:line`) |
|---|---|---|---|
| **Snake** | The player-controlled entity that moves around the board, grows when it eats fruit, and dies on collision. Its state is a deque of grid positions (head at front). | "player entity", "worm" | `Final_Game.cpp:49` (`class Snake`) |
| **Head** | The leading cell of a snake — the cell that moves into a new position each tick. Collision and food checks are performed on the head. | "front", "tip" | `Final_Game.cpp:70` (`getHead()`) |
| **Body** | All cells of a snake that are not the head, stored as a `deque<pair<int,int>>`. The tail cell is removed on a non-grow tick. | "tail", "segments" | `Final_Game.cpp:51` (`body`) |
| **Fruit / Food** | A single item placed randomly on the board. When the snake's head occupies the same cell, the snake grows by one cell and the score increases. | "apple", "pellet", "item" (use **Fruit** in UI text, **Food** as the spawn concept — these two were used interchangeably and caused confusion; see Flagged Ambiguities) | `Final_Game.cpp:113` (`food`), `Final_Game.cpp:37` (`FRUITS`) |
| **Board** | The 20×20 grid on which the game takes place. Row 0 and column 0/19 are wall cells; the interior is the playable area. | "arena", "field", "grid" | `Final_Game.cpp:42–43` (`ROWS`, `COLS`) |
| **Wall** | The boundary cells of the board (row 0, last row, column 0, last column). Hitting a wall ends the game. | "border", "edge" | `Final_Game.cpp:38` (`WALL`), `Final_Game.cpp:220–221` |
| **Obstacle** | A static cell placed in the interior of the board that the snake must avoid. Count increases as score rises. | "block", "hazard" | `Final_Game.cpp:39` (`OBSTACLE`), `Final_Game.cpp:115` |
| **Score** | An integer counter incremented each time a snake eats a fruit. There is one score per snake. | "points", "count" | `Final_Game.cpp:116` (`score`) |
| **High Score** | The highest score achieved across all snakes in the current session. Stored as a static class member. | "best score", "max score" | `Final_Game.cpp:118` (`highScore`) |
| **Direction** | One of four cardinal directions (UP, DOWN, LEFT, RIGHT) representing the current movement direction of a snake. A snake cannot reverse direction. | "heading", "movement" | `Final_Game.cpp:46` (`enum Direction`) |
| **Tick** | One iteration of the game loop: read input → update positions → check collisions → render. Speed is expressed as milliseconds per tick. | "frame", "step", "cycle" | `Final_Game.cpp:448–457` (the `while(true)` loop body) |
| **Speed** | The delay in milliseconds between ticks. Starts at 350 ms; decreases as score rises (minimum 60 ms). A lower value means a faster game. | "delay", "interval" | `Final_Game.cpp:119` (`speed`) |
| **Collision** | The event that ends the game: a snake's head entering a wall cell, an obstacle cell, or a cell already occupied by any snake body. | "crash", "death", "hit" | `Final_Game.cpp:90` (`isCollision()`) |
| **Grow** | The action of a snake extending its length by one cell on the tick it eats a fruit (the tail is not removed that tick). | "extend", "lengthen" | `Final_Game.cpp:78` (`move(bool grow)`) |
| **Spawn** | The act of placing a fruit or set of obstacles at random valid positions on the board. | "place", "generate", "create" | `Final_Game.cpp:160` (`spawnFood()`), `Final_Game.cpp:173` (`spawnObstacles()`) |
| **Player** | *(Implicit concept)* A human controlling one snake. The game supports two players. The codebase has no `Player` type; player state (snake + score) is scattered across `Game` fields. | — | Implicit; see Flagged Ambiguities |

---

## Flagged Ambiguities

| # | Problem | Where |
|---|---|---|
| 1 | **"Fruit" vs "Food"**: The variable holding the current item's position is named `food` (`Final_Game.cpp:113`) and the spawn function is `spawnFood()` (`Final_Game.cpp:160`), but the display string is `fruit` (`Final_Game.cpp:114`) and the array is `FRUITS` (`Final_Game.cpp:37`). Two words are used interchangeably for the same concept. Canonical term: **Fruit** for the game entity; **Food** is acceptable only as the verb phrase "spawn food". | `Final_Game.cpp:113–114`, `Final_Game.cpp:160`, `Final_Game.cpp:37` |
| 2 | **"Player" is an unnamed concept**: The game has two players, but there is no `Player` type. Player state (`snake`, `score`) is split across two parallel fields (`snake`/`snake2`, `score`/`score2`) in `Game`. The word "Player" appears only in UI strings (`"P1:"`, `"P2:"`, `Final_Game.cpp:268`). This is a drift between what the domain calls things and what the code models. | `Final_Game.cpp:111–117`, `Final_Game.cpp:268` |
| 3 | **"Speed" is inverted**: In everyday language "higher speed" means faster. In the code `speed` is the delay in milliseconds — a *higher* value means *slower*. This makes `speed = max(350 - score*10, 60)` read backwards. The canonical term should either be renamed `tickDelay` or its semantics documented explicitly. | `Final_Game.cpp:119`, `Final_Game.cpp:318`, `Final_Game.cpp:324` |

---

## Code Drift

| Domain term | What humans say | What code says | Notes |
|---|---|---|---|
| Fruit / Food | "eat a fruit" | `spawnFood()`, `food` field, `fruit` string | Two names for one concept — see Ambiguity #1 |
| Player | "Player 1", "Player 2" | no type; `snake`/`snake2`, `score`/`score2` | Concept exists in UI only — see Ambiguity #2 |
| Speed | "game speed" | `speed` = delay in ms | Semantics inverted — see Ambiguity #3 |

---

*Reviewed: Removed "Countdown" as a glossary term (it is a function name, not a domain concept). Removed "Cursor" (it is an implementation detail of terminal rendering, not part of the game domain). Corrected the definition of Speed to note the inversion. Added the Player ambiguity, which the tool did not flag despite being the most significant drift in the codebase.*
