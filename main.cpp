#include <cmath>
#include <iostream>

const int MIN_WORLD_SIZE = 3;
const int MAX_WORLD_SIZE = 32;

const char EMPTY = '.';
const char WALL = '#';
const char FOOD = '*';
const char SNAKE_HEAD = 'O';
const char SNAKE_BODY = 'o';

const char DIR_UP = 'w';
const char DIR_DOWN = 's';
const char DIR_LEFT = 'a';
const char DIR_RIGHT = 'd';

char field[MAX_WORLD_SIZE][MAX_WORLD_SIZE];

void initializeField(char field[][MAX_WORLD_SIZE], int n, int m, int snakeX,
                     int snakeY) {

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {

      if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
        field[i][j] = WALL;
      } else {
        field[i][j] = EMPTY;
      }
    }

    field[snakeX][snakeY] = SNAKE_HEAD;
  }
}
void printField(char field[][MAX_WORLD_SIZE], int n, int m) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      std::cout << field[i][j] << " ";
    }
    std::cout << '\n';
  }
}
bool validateWorldSize(int n, int m) {
  if (n < MIN_WORLD_SIZE) {
    std::cout << "Minimalniqt broi redove na poleto e " << MIN_WORLD_SIZE
              << ", molq vuvedete razmerite ontovo:\n";
    return false;
  }
  if (n > MAX_WORLD_SIZE) {
    std::cout << "Maksimalniqt broi redove na poleto e " << MAX_WORLD_SIZE
              << ", molq vuvedete razmerite ontovo:\n";
    return false;
  }
  if (m < MIN_WORLD_SIZE) {
    std::cout << "Minimalniqt broi koloni na poleto e " << MIN_WORLD_SIZE
              << ", molq vuvedete razmerite ontovo:\n";
    return false;
  }
  if (m > MAX_WORLD_SIZE) {
    std::cout << "Maksimalniqt broi koloni na poleto e " << MAX_WORLD_SIZE
              << ", molq vuvedete razmerite ontovo:\n";
    return false;
  }
  return true;
}

void inputFieldSize(int &n, int &m) {
  do {
    std::cin >> n >> m;
  } while (!validateWorldSize(n, m));
}

void clearScreen() {
  for (int i = 0; i < 100; i++) {
    std::cout << '\n';
  }
}

void moveSnake(char field[][MAX_WORLD_SIZE], int snakeX[], int snakeY[],
               int snakeSize, char dir) {

  field[snakeX[snakeSize - 1]][snakeY[snakeSize - 1]] = EMPTY;

  for (int i = 1; i < snakeSize; i++) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
    field[snakeX[i]][snakeY[i]] = SNAKE_BODY;
  }

  switch (dir) {
  case DIR_UP:
    snakeX[0]--;
    break;
  case DIR_DOWN:
    snakeX[0]++;
    break;
  case DIR_LEFT:
    snakeY[0]--;
    break;
  case DIR_RIGHT:
    snakeY[0]++;
    break;
  }

  field[snakeX[0]][snakeY[0]] = SNAKE_HEAD;
}

int main() {
  int n, m;
  int snakeX[32], snakeY[32];
  int snakeSize = 1;

  inputFieldSize(n, m);

  snakeX[0] = ceil((n - 2) / 2.0), snakeY[0] = ceil((m - 2) / 2.0);

  initializeField(field, n, m, snakeX[0], snakeY[0]);

  while (true) {

    clearScreen();
    printField(field, n, m);

    char dir;
    std::cin >> dir;

    int prevSnakeX = snakeX[0], prevSnakeY = snakeY[0];
    if (dir != 'w' && dir != 'a' && dir != 's' && dir != 'd') {
      std::cout << "Molq vuvedete enda or posokite w, a, s, d ";
      continue;
    }
    moveSnake(field, snakeX, snakeY, snakeSize, dir);
  }
  return 0;
}
