#include <bits/stdc++.h>
#include <conio.h>

using namespace std;

const int wid = 20;
const int ht = 10;

struct Point
{
    int x, y;
};

int main()
{
    Point head = {10, 5};
    bool running = true;

    cout << "Press q to exit : \n";

    while (running)
    {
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

        cout << frame << "\n";

        char key = _getch();
        switch (tolower(key))
        {
        case 'w':
            head.y--;
            break;
        case 'a':
            head.x--;
            break;
        case 's':
            head.y++;
            break;
        case 'd':
            head.x++;
            break;
        case 'q':
            running = false;
            break;
        }
    }

    cout << "Game exited....\n";
}