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

void initializeField(char field[][MAX_WORLD_SIZE], int n, int m) {

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {

      if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
        field[i][j] = WALL;
      } else {
        field[i][j] = EMPTY;
      }
    }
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

int main() {
  int n, m;

  inputFieldSize(n, m);
  initializeField(field, n, m);
  printField(field, n, m);

  int snakeX = n / 2, snakeY = n / 2;
  // while (true) {
  //   char dir;
  //   std::cin >> dir;
  //   switch (dir) { case DIR_DOWN: }
  // }
  return 0;
}
