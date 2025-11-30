#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h> // Use <conio.h> for Windows. For Linux, replace with <termios.h> input logic.

using namespace std;

const int WIDTH = 20;
const int HEIGHT = 15;
const char SHIP = 'A';
const char ASTEROID = 'O';
const char BULLET = '|';
const char EMPTY = ' ';
const char DEAD = 'X';

struct Entity {
    int x, y;
    char symbol;
    bool active;
};

void draw(const Entity& ship, const vector<Entity>& asteroids, const vector<Entity>& bullets) {
    vector<string> grid(HEIGHT, string(WIDTH, EMPTY));
    
    // Draw asteroids
    for (const auto& a : asteroids)
        if (a.active && a.y >= 0 && a.y < HEIGHT) grid[a.y][a.x] = a.symbol;
    // Draw bullets
    for (const auto& b : bullets)
        if (b.active && b.y >= 0 && b.y < HEIGHT) grid[b.y][b.x] = b.symbol;
    // Draw ship
    if (ship.active) grid[ship.y][ship.x] = ship.symbol;
    else grid[ship.y][ship.x] = DEAD;

    // Print grid
    for (const auto& row : grid)
        cout << row << endl;
}

void move_asteroids(vector<Entity>& asteroids) {
    for (auto& a : asteroids) {
        if (a.active) a.y++;
        if (a.y >= HEIGHT) a.active = false;
    }
}

void move_bullets(vector<Entity>& bullets) {
    for (auto& b : bullets) {
        if (b.active) b.y--;
        if (b.y < 0) b.active = false;
    }
}

void spawn_asteroid(vector<Entity>& asteroids) {
    for (auto& a : asteroids)
        if (!a.active) {
            a.x = rand() % WIDTH;
            a.y = 0;
            a.active = true;
            break;
        }
}

void check_bullet_hits(vector<Entity>& asteroids, vector<Entity>& bullets) {
    for (auto& b : bullets) {
        if (b.active) {
            for (auto& a : asteroids) {
                if (a.active && b.x == a.x && b.y == a.y) {
                    a.active = false;
                    b.active = false;
                }
            }
        }
    }
}

bool check_ship_collision(Entity& ship, const vector<Entity>& asteroids) {
    for (const auto& a : asteroids)
        if (a.active && a.x == ship.x && a.y == ship.y)
            return true;
    return false;
}

int main() {
    srand(time(0));

    Entity ship = { WIDTH / 2, HEIGHT - 1, SHIP, true };
    vector<Entity> asteroids(10, {0,0,ASTEROID,false});
    vector<Entity> bullets(5, {0,0,BULLET,false});
    int score = 0;
    bool running = true;
    char cmd;

    cout << "Controls: a=left, d=right, space=shoot, q=quit. Press Enter after each." << endl;

    while (running) {
        system("cls"); // For Linux: use system("clear");
        draw(ship, asteroids, bullets);
        cout << "Score: " << score << endl;

        // Input
        cmd = ' ';
        if (_kbhit()) cmd = _getch();
        if (cmd == 'a' && ship.x > 0) ship.x--;
        if (cmd == 'd' && ship.x < WIDTH - 1) ship.x++;
        if (cmd == 'q') break;
        if (cmd == ' '){
            // Shoot
            for (auto& b : bullets)
                if (!b.active) {
                    b.x = ship.x;
                    b.y = ship.y - 1;
                    b.active = true;
                    break;
                }
        }

        // Game logic
        if (rand() % 4 == 0) spawn_asteroid(asteroids); // Random asteroid

        move_asteroids(asteroids);
        move_bullets(bullets);

        check_bullet_hits(asteroids, bullets);

        score++;
        if (check_ship_collision(ship, asteroids)) {
            ship.active = false;
            running = false;
            cout << "Game Over! Final Score: " << score << endl;
            break;
        }

        // Small delay
        _sleep(150);
    }

    return 0;
}
