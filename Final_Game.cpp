#include <iostream>
#include <deque>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#endif

using namespace std;

// Emojis
string HEAD = "🦎";
string BODY = "🟢";
vector<string> FRUITS = {"🍎","🍌","🍉","🍇","🍓","🍒","🍑","🍊","🍍","🍐","🍈","🍋"};
string WALL = "⬛";

// Board size
const int ROWS = 20;
const int COLS = 20;

// Directions
enum Direction { UP, DOWN, LEFT, RIGHT };

// ================= Snake Class =================
class Snake {
private:
    deque<pair<int,int>> body;
    Direction dir;
public:
    Snake() {
        int startX = ROWS / 2;
        int startY = COLS / 2;
        body.push_back({startX, startY});
        body.push_back({startX, startY - 1});
        body.push_back({startX, startY - 2});
        dir = RIGHT;
    }

    pair<int,int> getHead() const { return body.front(); }

    void setDirection(Direction newDir) {
        if ((dir == UP && newDir == DOWN) || (dir == DOWN && newDir == UP) ||
            (dir == LEFT && newDir == RIGHT) || (dir == RIGHT && newDir == LEFT)) return;
        dir = newDir;
    }

    Direction getDirection() const { return dir; }

    void move(bool grow=false) {
        pair<int,int> head = body.front();
        switch(dir) {
            case UP: head.first--; break;
            case DOWN: head.first++; break;
            case LEFT: head.second--; break;
            case RIGHT: head.second++; break;
        }
        body.push_front(head);
        if (!grow) body.pop_back();
    }

    bool isCollision() const {
        pair<int,int> head = body.front();
        if (head.first <= 0 || head.first >= ROWS-1 || head.second <= 0 || head.second >= COLS-1)
            return true;
        for (size_t i = 1; i < body.size(); ++i)
            if (body[i] == head) return true;
        return false;
    }

    bool isOnSnake(pair<int,int> pos) const {
        for (const auto& seg : body)
            if (seg == pos) return true;
        return false;
    }

    const deque<pair<int,int>>& getBody() const { return body; }

    int getLength() const { return body.size(); }
};

// ================= Game Class =================
class Game {
private:
    Snake snake;
    pair<int,int> food;
    string fruit;
    int score;
    static int highScore;
    int speed; // in milliseconds

public:
    Game() {
        srand(time(0));
        score = 0;
        speed = 350; // start slow
        spawnFood();
    }

#ifndef _WIN32
    bool kbhit() {
        termios term;
        tcgetattr(0, &term);
        termios term2 = term;
        term2.c_lflag &= ~ICANON;
        tcsetattr(0, TCSANOW, &term2);
        int bytesWaiting;
        ioctl(0, FIONREAD, &bytesWaiting);
        tcsetattr(0, TCSANOW, &term);
        return bytesWaiting > 0;
    }

    char getch() {
        char buf = 0;
        termios old = {0};
        tcgetattr(0, &old);
        old.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(0, TCSANOW, &old);
        read(0, &buf, 1);
        tcsetattr(0, TCSANOW, &old);
        return buf;
    }
#endif

    void spawnFood() {
        bool onSnake;
        do {
            onSnake = false;
            food.first = rand() % (ROWS - 2) + 1;
            food.second = rand() % (COLS - 2) + 1;
            if (snake.isOnSnake(food)) onSnake = true;
        } while(onSnake);
        fruit = FRUITS[rand() % FRUITS.size()];
    }

    void resetCursor() {
#ifdef _WIN32
        COORD coord = {0,0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
        cout << "\033[H";
#endif
    }

    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        cout << "\033[2J\033[H";
#endif
    }

    void printBoard() {
        resetCursor();
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                if (r == 0 || r == ROWS-1 || c == 0 || c == COLS-1) {
                    cout << WALL;
                    continue;
                }

                bool printed = false;
                if (make_pair(r,c) == snake.getHead()) {
                    cout << HEAD;
                    printed = true;
                } else {
                    for (auto it = ++snake.getBody().begin(); it != snake.getBody().end(); ++it) {
                        if (make_pair(r,c) == *it) {
                            cout << BODY;
                            printed = true;
                            break;
                        }
                    }
                }

                if (!printed) {
                    if (make_pair(r,c) == food) cout << fruit;
                    else cout << "  ";
                }
            }
            cout << endl;
        }

        cout << "\nScore: " << score << " | High Score: " << highScore << endl;
        cout << "Controls: W ↑ | S ↓ | A ← | D → | Arrow keys | Ctrl+C to exit\n";
    }

    void processInput() {
#ifdef _WIN32
        if (_kbhit()) {
            int key = _getch();
            if (key == 224) key = _getch();
#else
        if (kbhit()) {
            int key = getch();
#endif
            switch(key) {
                case 'w': case 'W': case 72: snake.setDirection(UP); break;
                case 's': case 'S': case 80: snake.setDirection(DOWN); break;
                case 'a': case 'A': case 75: snake.setDirection(LEFT); break;
                case 'd': case 'D': case 77: snake.setDirection(RIGHT); break;
            }
        }
    }

    void update() {
        bool grow = (snake.getHead() == food);
        snake.move(grow);

        if (grow) {
            score++;
            if (score > highScore) highScore = score;
            spawnFood();

            // Increase speed dynamically based on score
            speed = max(350 - score * 10, 50);
        }

        if (snake.isCollision()) gameOver();
    }

    void gameOver() {
        clearScreen();
        cout << "💀 Game Over!\n";
        cout << "Your score: " << score << endl;
        cout << "🏆 Highest score: " << highScore << endl;
        cout << "\nPress R to Restart or Q to Quit.\n";
        cout.flush();

        char choice;
#ifdef _WIN32
        choice = _getch();
#else
        choice = getch();
#endif
        if (tolower(choice) == 'r') restart();
        else exit(0);
    }

    void restart() {
        snake = Snake();
        score = 0;
        speed = 350; // reset to initial speed
        spawnFood();
    }

    void run() {
#ifdef _WIN32
        system("chcp 65001 >nul");
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hOut, &cursorInfo);
        cursorInfo.bVisible = false;
        SetConsoleCursorInfo(hOut, &cursorInfo);
#else
        cout << "\033[?25l";
#endif

        while(true) {
            processInput();
            update();
            printBoard();

#ifdef _WIN32
            Sleep(speed);
#else
            usleep(speed * 1000);
#endif
        }
    }
};

// Initialize static member
int Game::highScore = 0;

// ================= Main =================
int main() {
#ifdef _WIN32
    system("chcp 65001 >nul");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Game game;
    game.run();
    return 0;
}