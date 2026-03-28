#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>

struct Coordinate
{
    int x, y;
};

int main()
{
    std::string line;
    std::string path = "input.txt";
    std::vector<std::string> maze;

    std::ifstream file(path);
    Coordinate start{ -1, -1 }, finish{ -1, -1 };

    // считывание лабиринта и нахождение координат старта и финиша
    if (file.is_open())
    {
        while (std::getline(file, line))
        {
            if (!line.empty())
            {
                maze.push_back(line);
            }
            for (int i = 0; i < line.size(); i++)
            {
                if (line[i] == 'S') start = { (int)maze.size() - 1, i };
                if (line[i] == 'F') finish = { (int)maze.size() - 1, i };
            }
        }

        file.close();
    }

    if (maze.empty() || maze[0].empty()) return 0;

    int row = maze.size();
    int col = maze[0].size();

    // parent хранит координату предыдущей клетки для восстановления пути и еще не пройденных клеток (-1)
    std::vector<std::vector<Coordinate>> parent(row, std::vector<Coordinate>(col, { -1, -1 }));
    std::queue<Coordinate> q;

    q.push(start);
    parent[start.x][start.y] = { -2, -2 };  // начало

    int movements[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    // алгоритм BFS обход лабиринта по линиям до нахождения финиша
    while (!q.empty())
    {
        auto curr = q.front();
        q.pop();

        if (curr.x == finish.x && curr.y == finish.y) break;

        for (auto& d : movements)
        {
            int nextX = curr.x + d[0];
            int nextY = curr.y + d[1];

            // Проверка границ, препятствий и того, что клетка еще не была посещена
            if (nextX >= 0 && nextX < row && nextY >= 0 && nextY < col && maze[nextX][nextY] != 'x' && parent[nextX][nextY].x == -1)
            {
                parent[nextX][nextY] = curr;
                q.push({ nextX, nextY });
            }
        }
    }

    // Обратный обход от финиша к старту для отрисовки пути
    if (parent[finish.x][finish.y].x != -1)
    {
        Coordinate curr = parent[finish.x][finish.y];
        while (curr.x != start.x || curr.y != start.y)
        {
            maze[curr.x][curr.y] = '*';
            curr = parent[curr.x][curr.y];
        }
    }

    // Вывод пути прохождения лабиринта
    for (const auto& line : maze)
    {
        std::cout << line << "\n";
    }

    return 0;
}