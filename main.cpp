#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>

using namespace std;

const int wid = 20;
const int ht = 10;

struct Point
{
    int x, y;
};

enum class Dir
{
    Up,
    Down,
    Left,
    Right
};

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

int main()
{
    Point head = {10, 5};
    bool running = true;
    Dir dir = Dir::Right;

    cout << "Press q to exit : \n";

    setCursorVisible(false);
    system("cls");
    while (running)
    {
        moveCursorToTop();
        string frame;
        for (int y = 0; y <= ht + 1; y++)
        {
            for (int x = 0; x <= wid + 1; x++)
            {
                if (y == 0 || y == ht + 1)
                {
                    frame += '#';
                }
                else if (x == 0 || x == wid + 1)
                {
                    frame += '#';
                }
                else if (x == head.x && y == head.y)
                {
                    frame += 'O';
                }
                else
                {
                    frame += ' ';
                }
            }
            frame += '\n';
        }

        cout << frame;
        if (_kbhit())
        {
            char key = _getch();
            switch (tolower(key))
            {
            case 'w':
                dir = Dir::Up;
                break;
            case 'a':
                dir = Dir::Left;
                break;
            case 's':
                dir = Dir::Down;
                break;
            case 'd':
                dir = Dir::Right;
                break;
            case 'q':
                running = false;
                break;
            }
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
        Sleep(200);
    }
    setCursorVisible(true);
    cout << "Game exited....\n";
}