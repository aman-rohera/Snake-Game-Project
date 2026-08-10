#include <iostream>
#include <deque>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <limits>
#include <cctype>

#ifdef _WIN32
  #include <conio.h>
  #include <windows.h>
#else
  #include <unistd.h>
  #include <termios.h>
  #include <sys/ioctl.h>
  #include <cstdio>
#endif

using namespace std;

// COLORS
const string RESET   = "\033[0m";
const string RED     = "\033[31m";
const string GREEN   = "\033[32m";
const string YELLOW  = "\033[33m";
const string BLUE    = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN    = "\033[36m";
const string WHITE   = "\033[37m";
const string GRAY    = "\033[90m";
const string BOLD    = "\033[1m";

// SYMBOLS
string HEAD = "🐍";
string BODY = "🟢";
vector<string> FRUITS = {"🍎","🍌","🍉","🍇","🍓","🍒","🍑","🍊","🍍","🍐","🍈","🍋"};
string WALL = "⬛";
string OBSTACLE = "⬜";

// BOARD SETTINGS
const int ROWS = 20;
const int COLS = 20;

// DIRECTIONS
enum Direction { UP, DOWN, LEFT, RIGHT };

// Snake Class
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

    Snake(int startRow, int startCol, Direction initDir) {
        body.push_back({startRow, startCol});
        body.push_back({startRow, startCol - 1});
        body.push_back({startRow, startCol - 2});
        dir = initDir;
    }

    pair<int,int> getHead() const { return body.front(); }

    void setDirection(Direction newDir) {
        if ((dir == UP && newDir == DOWN) || (dir == DOWN && newDir == UP) ||
            (dir == LEFT && newDir == RIGHT) || (dir == RIGHT && newDir == LEFT)) return;
        dir = newDir;
    }

    void move(bool grow=false) {
        auto head = body.front();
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
        auto head = body.front();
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
};

// 🎮 Game Class
class Game {
private:
    Snake snake;
    Snake snake2;
    pair<int,int> food;
    string fruit;
    vector<pair<int,int>> obstacles;
    int score;
    int score2;
    static int highScore;
    int speed;
    bool paused;

public:
    Game() : snake2(ROWS/2 + 4, COLS/2, RIGHT) {
        srand(static_cast<unsigned>(time(0)));
        score = 0;
        score2 = 0;
        speed = 350;
        paused = false;
        spawnObstacles(8);
        spawnFood();
    }

#ifndef _WIN32
    bool kbhit() {
        termios term;
        tcgetattr(0, &term);
        termios raw = term;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(0, TCSANOW, &raw);
        int bytesWaiting = 0;
        ioctl(0, FIONREAD, &bytesWaiting);
        tcsetattr(0, TCSANOW, &term);
        return bytesWaiting > 0;
    }

    char getch() {
        char buf = 0;
        termios old = {0};
        tcgetattr(0, &old);
        termios raw = old;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(0, TCSANOW, &raw);
        read(0, &buf, 1);
        tcsetattr(0, TCSANOW, &old);
        return buf;
    }
#endif

    // Food & Obstacles
    void spawnFood() {
        bool invalid;
        do {
            invalid = false;
            food = {rand() % (ROWS - 2) + 1, rand() % (COLS - 2) + 1};
            if (snake.isOnSnake(food)) invalid = true;
            if (snake2.isOnSnake(food)) invalid = true;
            for (auto &obs : obstacles)
                if (obs == food) invalid = true;
        } while(invalid);
        fruit = FRUITS[rand() % FRUITS.size()];
    }

    void spawnObstacles(int count) {
        obstacles.clear();
        for (int i = 0; i < count; ++i) {
            pair<int,int> pos;
            bool bad;
            do {
                bad = false;
                pos = {rand() % (ROWS - 2) + 1, rand() % (COLS - 2) + 1};
                if (snake.isOnSnake(pos)) bad = true;
                if (snake2.isOnSnake(pos)) bad = true;
                if (pos == food) bad = true;
                for (auto &o : obstacles) if (o == pos) bad = true;
            } while (bad);
            obstacles.push_back(pos);
        }
    }

    bool isObstacle(pair<int,int> pos) const {
        for (auto &o : obstacles)
            if (o == pos) return true;
        return false;
    }

    // Cursor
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

    // Print board (clean bottom)
    void printBoard() {
        resetCursor();

        for (int r = 0; r < ROWS - 1; ++r) {  // skip last row
            for (int c = 0; c < COLS; ++c) {
                if (r == 0 || c == 0 || c == COLS - 1) {
                    cout << BLUE << WALL << RESET;
                    continue;
                }

                bool printed = false;
                if (make_pair(r,c) == snake.getHead()) {
                    cout << YELLOW << HEAD << RESET;
                    printed = true;
                } else if (make_pair(r,c) == snake2.getHead()) {
                    cout << MAGENTA << HEAD << RESET;
                    printed = true;
                } else {
                    for (auto it = ++snake.getBody().begin(); it != snake.getBody().end(); ++it) {
                        if (*it == make_pair(r,c)) {
                            cout << GREEN << BODY << RESET;
                            printed = true;
                            break;
                        }
                    }
                    if (!printed) {
                        for (auto it = ++snake2.getBody().begin(); it != snake2.getBody().end(); ++it) {
                            if (*it == make_pair(r,c)) {
                                cout << CYAN << BODY << RESET;
                                printed = true;
                                break;
                            }
                        }
                    }
                }

                if (!printed) {
                    if (make_pair(r,c) == food)
                        cout << RED << fruit << RESET;
                    else if (isObstacle({r,c}))
                        cout << GRAY << OBSTACLE << RESET;
                    else
                        cout << "  ";
                }
            }
            cout << '\n';
        }

        // Draw one clean bottom border
        for (int i = 0; i < COLS; ++i)
            cout << BLUE << WALL << RESET;
        cout << '\n';

        cout << "\n" << YELLOW << "P1: " << score << RESET << "  " << MAGENTA << "P2: " << score2 << RESET << "  " << CYAN << "High Score: " << highScore << RESET << "\n";
        cout << CYAN << "Controls: P1 = WASD | P2 = Arrow Keys | P = Pause | R = Restart | Ctrl+C = Exit\n" << RESET;
        if (paused)
            cout << MAGENTA << "\n⏸️  Game Paused — Press P to Resume\n" << RESET;

        cout.flush();
    }

    // Input
    void processInput() {
#ifdef _WIN32
        if (_kbhit()) {
            int key = _getch();
            if (key == 224) {
                int arrow = _getch();
                switch (arrow) {
                    case 72: snake2.setDirection(UP); break;
                    case 80: snake2.setDirection(DOWN); break;
                    case 75: snake2.setDirection(LEFT); break;
                    case 77: snake2.setDirection(RIGHT); break;
                }
            } else {
                switch (key) {
                    case 'w': case 'W': snake.setDirection(UP); break;
                    case 's': case 'S': snake.setDirection(DOWN); break;
                    case 'a': case 'A': snake.setDirection(LEFT); break;
                    case 'd': case 'D': snake.setDirection(RIGHT); break;
                    case 'p': case 'P': paused = !paused; break;
                    case 'r': case 'R': restart(); break;
                }
            }
        }
#endif
    }

    // Update logic
    void update() {
        if (paused) return;

        bool grow = (snake.getHead() == food);
        bool grow2 = (snake2.getHead() == food);
        snake.move(grow);
        snake2.move(grow2);

        if (grow) {
            score++;
            if (score > highScore) highScore = score;
            spawnFood();
            if (score % 5 == 0 && obstacles.size() < 25)
                spawnObstacles(obstacles.size() + 2);
            speed = max(350 - score * 10, 60);
        }
        if (grow2) {
            score2++;
            if (score2 > highScore) highScore = score2;
            if (!grow) spawnFood();
            speed = max(350 - (score + score2) * 10, 60);
        }

        bool lost1 = snake.isCollision() || isObstacle(snake.getHead()) || snake2.isOnSnake(snake.getHead());
        bool lost2 = snake2.isCollision() || isObstacle(snake2.getHead()) || snake.isOnSnake(snake2.getHead());
        if (lost1 || lost2)
            gameOver(lost1, lost2);
    }

    // Game Over — Fixed (No Ctrl+C Needed)
    void gameOver(bool p1Lost, bool p2Lost) {
#ifdef _WIN32
        // Re-enable cursor visibility for input prompt
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        GetConsoleCursorInfo(hOut, &info);
        info.bVisible = true;
        SetConsoleCursorInfo(hOut, &info);
#else
        cout << "\033[?25h"; // show cursor
#endif

        clearScreen();

#ifdef _WIN32
        Sleep(100); // small delay to refresh buffer
#else
        usleep(100000);
#endif

        cout << RED << BOLD << "💀 GAME OVER!\n" << RESET;
        if (p1Lost && p2Lost) cout << MAGENTA << "Both snakes crashed!\n" << RESET;
        else if (p1Lost) cout << MAGENTA << "Player 1 lost!\n" << RESET;
        else cout << MAGENTA << "Player 2 lost!\n" << RESET;
        cout << YELLOW << "P1 score: " << score << RESET << "  " << MAGENTA << "P2 score: " << score2 << RESET << '\n';
        cout << CYAN << "🏆 High Score: " << highScore << RESET << "\n\n";
        cout << WHITE << "Press R to Restart or Q to Quit.\n" << RESET;
        cout.flush();

        char choice;
#ifdef _WIN32
        choice = _getch();
#else
        choice = getch();
#endif

        if (tolower(choice) == 'r') restart();
        else {
            cout << RESET;
            exit(0);
        }
    }

    void restart() {
        snake = Snake();
        snake2 = Snake(ROWS/2 + 4, COLS/2, RIGHT);
        score = 0;
        score2 = 0;
        speed = 350;
        paused = false;
        spawnObstacles(8);
        spawnFood();
        clearScreen();
    }

    //Countdown before game start
    void countdown() {
        vector<string> nums = {"3", "2", "1", "GO!"};
        vector<string> colors = {RED, YELLOW, GREEN, CYAN};
        for (int i = 0; i < 4; ++i) {
            resetCursor();
            cout << BOLD << colors[i] << "\n\n\t\t" << nums[i] << RESET << endl;
#ifdef _WIN32
            Sleep(700);
#else
            usleep(700000);
#endif
        }
        clearScreen();
    }

    // Intro screen
    void showIntro() {
        clearScreen();
        cout << BOLD << CYAN << "==============================================\n";
        cout << "          🐍 " << GREEN << "WELCOME TO THE " << YELLOW << "SNAKE GAME" 
             << CYAN << " 🐍\n";
        cout << "==============================================\n\n" << RESET;
        cout << YELLOW << "🎯 Objective:\n" << RESET;
        cout << WHITE << "  Eat fruits " << RED << "🍎" << WHITE 
             << " to grow longer.\n";
        cout << "  Avoid hitting the " << BLUE << "walls" << WHITE 
             << " (" << BLUE << WALL << WHITE << "), " << GRAY 
             << "obstacles" << WHITE << " (" << GRAY << OBSTACLE << WHITE 
             << "), or yourself!\n\n";
        cout << GREEN << "🎮 Controls:\n" << RESET;
        cout << CYAN << "  W / ↑  → Move Up\n";
        cout << "  S / ↓  → Move Down\n";
        cout << "  A / ←  → Move Left\n";
        cout << "  D / →  → Move Right\n";
        cout << "  P      → Pause / Resume\n";
        cout << "  R      → Restart Game\n";
        cout << "  Ctrl+C → Quit Anytime\n\n" << RESET;
        cout << MAGENTA << "💡 Tip: Obstacles increase as you score higher!\n\n" << RESET;
        cout << BOLD << YELLOW << "Press ENTER to start your journey... 🐍🍎\n" << RESET;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        countdown();
    }

    // Run loop
    void run() {
#ifdef _WIN32
        system("chcp 65001 >nul");
        SetConsoleOutputCP(CP_UTF8);
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        GetConsoleCursorInfo(hOut, &info);
        info.bVisible = false;
        SetConsoleCursorInfo(hOut, &info);
#else
        cout << "\033[?25l";
#endif
        showIntro();

        while (true) {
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

int Game::highScore = 0;

//MAIN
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
}