#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

const int MIN_WORLD_SIZE = 3;
const int MAX_WORLD_SIZE = 32;
const int MAX_SNAKE_SIZE = MAX_WORLD_SIZE * MAX_WORLD_SIZE;
const int FOOD_SPAWN_CHANCE = 100;

const char EMPTY = '.';
const char WALL = '#';
const char FOOD = 'A';
const char SNAKE_HEAD = 'O';
const char SNAKE_BODY = 'o';

const char DIR_UP = 'w';
const char DIR_DOWN = 's';
const char DIR_LEFT = 'a';
const char DIR_RIGHT = 'd';

char field[MAX_WORLD_SIZE][MAX_WORLD_SIZE];

int randomInRange(int min, int max) { return min + rand() % (max - min + 1); }

void placeFood(char field[][MAX_WORLD_SIZE], int n, int m, int numOfFood) {
  while (numOfFood > 0) {
    int foodX = randomInRange(1, n - 2);
    int foodY = randomInRange(1, m - 2);

    if (field[foodX][foodY] == EMPTY) {
      field[foodX][foodY] = FOOD;
      numOfFood--;
    }
  }
}

bool hasEmptyCell(char field[][MAX_WORLD_SIZE], int n, int m) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (field[i][j] == EMPTY) {
        return true;
      }
    }
  }
  return false;
}

void trySpawnFood(char field[][MAX_WORLD_SIZE], int n, int m) {
  if (randomInRange(1, 100) <= FOOD_SPAWN_CHANCE && hasEmptyCell(field, n, m)) {
    placeFood(field, n, m, 1);
  }
}

void initializeField(char field[][MAX_WORLD_SIZE], int n, int m, int snakeX,
                     int snakeY) {

  int numOfFood = randomInRange((n + m) / 5, (n + m) / 3);
  int freeCells = (n - 2) * (m - 2) - 1;

  if (numOfFood > freeCells) {
    numOfFood = freeCells;
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {

      if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
        field[i][j] = WALL;
      } else {
        field[i][j] = EMPTY;
      }
    }
  }

  field[snakeX][snakeY] = SNAKE_HEAD;
  placeFood(field, n, m, numOfFood);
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

void clearScreen() { std::cout << "\033[2J\033[H"; }

bool willHitWall(char field[][MAX_WORLD_SIZE], char dir, int snakeHeadX,
                 int snakeHeadY) {
  int futureHeadX = snakeHeadX, futureHeadY = snakeHeadY;

  switch (dir) {
  case DIR_UP:
    futureHeadX = snakeHeadX - 1;
    break;
  case DIR_DOWN:
    futureHeadX = snakeHeadX + 1;
    break;
  case DIR_LEFT:
    futureHeadY = snakeHeadY - 1;
    break;
  case DIR_RIGHT:
    futureHeadY = snakeHeadY + 1;
    break;
  }

  return field[futureHeadX][futureHeadY] == WALL;
}

bool willHitSelf(char field[][MAX_WORLD_SIZE], char dir, int snakeHeadX,
                 int snakeHeadY) {
  int futureHeadX = snakeHeadX, futureHeadY = snakeHeadY;

  switch (dir) {
  case DIR_UP:
    futureHeadX = snakeHeadX - 1;
    break;
  case DIR_DOWN:
    futureHeadX = snakeHeadX + 1;
    break;
  case DIR_LEFT:
    futureHeadY = snakeHeadY - 1;
    break;
  case DIR_RIGHT:
    futureHeadY = snakeHeadY + 1;
    break;
  }

  return field[futureHeadX][futureHeadY] == SNAKE_BODY;
}

bool willEatFood(char field[][MAX_WORLD_SIZE], char dir, int snakeHeadX,
                 int snakeHeadY) {
  int futureHeadX = snakeHeadX, futureHeadY = snakeHeadY;

  switch (dir) {
  case DIR_UP:
    futureHeadX = snakeHeadX - 1;
    break;
  case DIR_DOWN:
    futureHeadX = snakeHeadX + 1;
    break;
  case DIR_LEFT:
    futureHeadY = snakeHeadY - 1;
    break;
  case DIR_RIGHT:
    futureHeadY = snakeHeadY + 1;
    break;
  }

  return field[futureHeadX][futureHeadY] == FOOD;
}
bool moveSnake(char field[][MAX_WORLD_SIZE], int snakeX[], int snakeY[],
               int &snakeSize, char dir) {
  if (willHitWall(field, dir, snakeX[0], snakeY[0]) ||
      willHitSelf(field, dir, snakeX[0], snakeY[0])) {
    return false;
  }
  if (willEatFood(field, dir, snakeX[0], snakeY[0])) {

    int lastElementX = snakeX[snakeSize - 1],
        lastElementY = snakeY[snakeSize - 1];
    snakeSize++;
    switch (dir) {
    case DIR_UP:
      snakeX[snakeSize - 1] = lastElementX + 1;
      snakeY[snakeSize - 1] = lastElementY;
      break;
    case DIR_DOWN:
      snakeX[snakeSize - 1] = lastElementX - 1;
      snakeY[snakeSize - 1] = lastElementY;
      break;
    case DIR_LEFT:
      snakeX[snakeSize - 1] = lastElementX;
      snakeY[snakeSize - 1] = lastElementY + 1;
      break;
    case DIR_RIGHT:
      snakeX[snakeSize - 1] = lastElementX;
      snakeY[snakeSize - 1] = lastElementY - 1;
      break;
    }
  }

  // Last snake's body part
  if (field[snakeX[snakeSize - 1]][snakeY[snakeSize - 1]] != WALL) {
    field[snakeX[snakeSize - 1]][snakeY[snakeSize - 1]] = EMPTY;
  }

  // The body should follow the snake's head
  for (int i = snakeSize - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];

    // if(field[snakeX[i]][snakeY[i]] == WALL) continue;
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

  // Snake Head
  field[snakeX[0]][snakeY[0]] = SNAKE_HEAD;

  return true;
}

void printSnakeCoordinates(int snakeX[], int snakeY[], int snakeSize) {
  std::cout << "Duljina: " << snakeSize << '\n';

  for (int i = 0; i < snakeSize; i++) {

    if (i == 0) {
      std::cout << "\n HEAD:";
    } else {
      std::cout << "\n BODY: ";
    }
    std::cout << snakeX[i] << " " << snakeY[i] << '\n';
  }
}

int main() {
  srand(time(nullptr));

  int n, m;
  int snakeX[MAX_SNAKE_SIZE], snakeY[MAX_SNAKE_SIZE];
  int snakeSize = 1;

  inputFieldSize(n, m);
  system("stty -icanon -echo");
  snakeX[0] = ceil((n - 2) / 2.0), snakeY[0] = ceil((m - 2) / 2.0);

  initializeField(field, n, m, snakeX[0], snakeY[0]);

  while (true) {

    clearScreen();
    printField(field, n, m);

    // printSnakeCoordinates(snakeX, snakeY, snakeSize);

    char dir;
    std::cin >> dir;

    int prevSnakeX = snakeX[0], prevSnakeY = snakeY[0];
    if (dir != 'w' && dir != 'a' && dir != 's' && dir != 'd') {
      std::cout << "Molq vuvedete enda or posokite w, a, s, d ";
      continue;
    }

    int prevSnakeSize = snakeSize;

    if (!moveSnake(field, snakeX, snakeY, snakeSize, dir)) {
      break;
    }

    if (snakeSize > prevSnakeSize) {
      trySpawnFood(field, n, m);
    }
  }
  system("stty icanon echo");
  return 0;
}
