# 🐍 Emoji Snake Game (C++ Console Edition)

A fun and colorful **Snake Game** implemented in **C++**, playable right in your terminal!
Built using standard C++ libraries with full cross-platform support for **Windows**, **Linux**, and **macOS**.

---

## 🎮 Features

* 🦎 **Emoji-based graphics** for a fun visual experience
* 🍎 **Random fruit spawning** with multiple emoji fruits
* 💥 **Collision detection** for walls and self
* ⏩ **Dynamic speed increase** as your score grows
* 💾 **High Score tracking** (stored during runtime)
* 🧭 **Cross-platform keyboard input** (works on Windows and Linux/macOS)
* 🔁 **Restart option** after Game Over

---

## 🧱 Controls

| Key            | Action                    |
| -------------- | ------------------------- |
| **W** or **↑** | Move Up                   |
| **S** or **↓** | Move Down                 |
| **A** or **←** | Move Left                 |
| **D** or **→** | Move Right                |
| **Ctrl + C**   | Quit Game                 |
| **R**          | Restart (after Game Over) |
| **Q**          | Quit (after Game Over)    |

---

## ⚙️ Installation & Run

### 🔹 Windows

1. Open **Command Prompt** or **PowerShell**.
2. Make sure you have a C++ compiler (like `g++` from MinGW).
3. Compile and run:

   ```bash
   g++ snake.cpp -o snake
   snake.exe
   ```

### 🔹 Linux / macOS

1. Open a terminal.
2. Make sure `g++` is installed:

   ```bash
   sudo apt install g++   # Ubuntu/Debian
   ```
3. Compile and run:

   ```bash
   g++ snake.cpp -o snake
   ./snake
   ```

---

## 🧩 Project Structure

```
📁 Snake-Game
 ┣ 📜 snake.cpp     # Main game source code
 ┣ 📜 README.md     # Project documentation (this file)
```

---

## 🧠 How It Works

* The **Snake** is represented using a `deque` of coordinate pairs `(row, col)`.
* The **Board** is a 20x20 grid with walls (`⬛`) around it.
* **Input** is handled asynchronously so the game runs smoothly while waiting for user keypresses.
* The **Game Loop** continuously updates:

  1. Checks for input
  2. Moves the snake
  3. Detects collisions
  4. Draws the updated board

---

## 🌈 Emojis Used

| Element    | Emoji                               |
| ---------- | ----------------------------------- |
| Snake Head | 🦎                                  |
| Snake Body | 🟢                                  |
| Fruits     | 🍎 🍌 🍉 🍇 🍓 🍒 🍑 🍊 🍍 🍐 🍈 🍋 |
| Wall       | ⬛                                   |

> 💡 *Make sure your terminal supports UTF-8 encoding and emoji display.*

---

## 🏆 Example Gameplay

```
⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛
⬛                🍉                ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛           🟢🟢🟢🦎             ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛                                  ⬛
⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛⬛


Score: 3 | High Score: 5
Controls: W ↑ | S ↓ | A ← | D → | Ctrl+C to exit
```

---

## 🧑‍💻 Author

**Aman Rohera**
🎓 College Project Submission
💬 Developed using C++ and Standard Library (No external dependencies)

---

## 📜 License

This project is open source and available under the **MIT License**.
Feel free to modify or improve it!

---
