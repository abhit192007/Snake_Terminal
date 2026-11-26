#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>

using namespace std;

const int wid = 15;
const int ht = 15;

struct Point
{
    int x, y;
};

bool operator==(const Point &a, const Point &b)
{
    if (a.x == b.x && a.y == b.y)
        return true;
    return false;
}

bool operator!=(const Point &a, const Point &b)
{
    return !(a == b);
}

enum class Dir
{
    Up,
    Down,
    Left,
    Right
};

enum class GameResult
{
    Crashed,
    quit
};

int loadHighScore()
{
    ifstream fin("HighScore.txt");
    int score = 0;
    fin >> score;
    return score;
}

void saveHighScore(int score)
{
    ofstream fout("HighScore.txt");
    fout << score;
}

void updateHighScore(int score)
{
    if (score > loadHighScore())
    {
        cout << "\nNEW HIGH SCOREE !!!\n";
        saveHighScore(score);
        cout << "\nUpdated High Score : " + to_string(loadHighScore()) + "\n";
    }
}

void moveCursorToTop()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD topLeft = {0, 0};
    SetConsoleCursorPosition(console, topLeft);
}

void setCursorVisible(bool visible)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(console, &info);
    info.bVisible = visible;
    SetConsoleCursorInfo(console, &info);
}

bool HitsWall(Point p)
{
    if (p.x <= 0 || p.x >= wid + 1 || p.y <= 0 || p.y >= ht + 1)
        return true;
    return false;
}

bool isOnSnake(deque<Point> &snake, Point food)
{
    for (Point x : snake)
    {
        if (food == x)
            return true;
    }
    return false;
}

Point spawnFood(deque<Point> &snake, mt19937 &rng)
{
    uniform_int_distribution<int> randX(1, wid);
    uniform_int_distribution<int> randY(1, ht);

    Point food = {randX(rng), randY(rng)};
    if (isOnSnake(snake, food))
        food = spawnFood(snake, rng);
    return food;
}

string buildFrame(deque<Point> &snake, Point food, int &score)
{
    string frame;
    for (int y = 0; y <= ht + 1; y++)
    {
        for (int x = 0; x <= wid + 1; x++)
        {
            if (y == 0 || y == ht + 1)
            {
                frame += "##";
            }
            else if (x == 0 || x == wid + 1)
            {
                frame += "##";
            }
            else if (x == snake.front().x && y == snake.front().y)
            {
                frame += "@@";
            }
            else if (isOnSnake(snake, {x, y}))
            {
                frame += "oo";
            }
            else if (x == food.x && y == food.y)
            {
                frame += "**";
            }
            else
            {
                frame += "  ";
            }
        }
        frame += '\n';
    }
    frame += "Score : " + to_string(score) + "\n";
    frame += "HIGH SCORE : " + to_string(loadHighScore()) + "\n";

    return frame;
}

bool isOpposite(Dir a, Dir b)
{
    return ((a == Dir::Right && b == Dir::Left) || (a == Dir::Left && b == Dir::Right) || (a == Dir::Up && b == Dir::Down) || (a == Dir::Down && b == Dir::Up));
}

GameResult PlayGame(mt19937 &rng)
{
    deque<Point> snake;
    snake.push_back({10, 5});
    Point head = snake.front();
    Dir dir = Dir::Right;
    Dir temp = dir;
    Point food = {0, 0};
    int score = 0;

    setCursorVisible(false);
    system("cls");

    food = spawnFood(snake, rng);

    while (true)
    {
        moveCursorToTop();
        string frame = buildFrame(snake, food, score);
        cout << frame;
        if (_kbhit())
        {
            char key = _getch();

            switch (tolower(key))
            {
            case 'w':
                temp = Dir::Up;
                break;
            case 'a':
                temp = Dir::Left;
                break;
            case 's':
                temp = Dir::Down;
                break;
            case 'd':
                temp = Dir::Right;
                break;
            case 'q':
                cout << "Game ended\n";
                return GameResult::quit;
                break;
            }
            if (!isOpposite(temp, dir))
                dir = temp;
        }
        switch (dir)
        {
        case Dir::Up:
            head.y--;
            break;
        case Dir::Down:
            head.y++;
            break;
        case Dir::Left:
            head.x--;
            break;
        case Dir::Right:
            head.x++;
            break;
        }

        if (HitsWall(head))
        {
            cout << "\nGame Over!! You Crashedd\n";
            updateHighScore(score);
            return GameResult::Crashed;
        }

        if (head == food)
        {
            score += 10;
            if (isOnSnake(snake, head))
            {
                cout << "\nGame Over!! You Ran into Yourself\n";
                updateHighScore(score);
                return GameResult::Crashed;
            }
            snake.push_front(head);
            food = spawnFood(snake, rng);
        }
        else if (head != food)
        {
            snake.pop_back();
            if (isOnSnake(snake, head))
            {
                cout << "\nGame Over!! You Ran into Yourself\n";
                updateHighScore(score);
                return GameResult::Crashed;
            }
            snake.push_front(head);
        }

        Sleep(max(60, 200 - score));
    }
}

int main()
{
    mt19937 rng(random_device{}());
    GameResult Result = PlayGame(rng);
    while (true)
    {
        if (Result == GameResult::quit)
            break;
        cout << "\nPress r to restart and q to exitt !!!\n";
        char choice = _getch();
        if (tolower(choice) == 'r')
            Result = PlayGame(rng);
        if (tolower(choice) == 'q')
            break;
    }
}