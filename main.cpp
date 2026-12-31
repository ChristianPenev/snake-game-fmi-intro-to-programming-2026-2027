#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

const int MIN_WORLD_SIZE = 3;
const int MAX_WORLD_SIZE = 32;
const int MAX_SNAKE_SIZE = MAX_WORLD_SIZE * MAX_WORLD_SIZE;
const int FOOD_SPAWN_CHANCE = 100;

const int SNAKE_START_LENGTH = 1;
const int SNAKE_START_ENERGY = 20;
const int SNAKE_START_LIVES = 3;

const char EMPTY = '.';
const char WALL = '#';
const char FOOD = 'A';
const char SNAKE_HEAD = 'O';
const char SNAKE_BODY = 'o';
const char POISON = 'X';
const char MINE = '*';
const char SPELL = '+';
const char EXPLOSION = '%';
const char SNAKE_DEAD = 'x';

const int EXPLOSION_RADIUS = 2;
const int EXPLOSION_FRAME_MS = 120;
const int DEATH_ANIMATION_MS = 800;

const char DIR_UP = 'w';
const char DIR_DOWN = 's';
const char DIR_LEFT = 'a';
const char DIR_RIGHT = 'd';

char field[MAX_WORLD_SIZE][MAX_WORLD_SIZE];

int randomInRange(int min, int max) { return min + rand() % (max - min + 1); }

void placeItems(char field[][MAX_WORLD_SIZE], int n, int m, char item,
                int count) {
  while (count > 0) {
    int x = randomInRange(1, n - 2);
    int y = randomInRange(1, m - 2);

    if (field[x][y] == EMPTY) {
      field[x][y] = item;
      count--;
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
    placeItems(field, n, m, FOOD, 1);
  }
}

void initializeField(char field[][MAX_WORLD_SIZE], int n, int m, int snakeX,
                     int snakeY) {

  int numOfFood = randomInRange((n + m) / 5, (n + m) / 3);
  int numOfPoison = randomInRange((n + m) / 10, (n + m) / 6);
  int numOfMines = randomInRange((n + m) / 12, (n + m) / 8);
  int numOfSpells = randomInRange(1, 1 + (n + m) / 16);
  int freeCells = (n - 2) * (m - 2) - 1;

  if (numOfFood > freeCells) {
    numOfFood = freeCells;
  }
  freeCells -= numOfFood;

  if (numOfPoison > freeCells) {
    numOfPoison = freeCells;
  }
  freeCells -= numOfPoison;

  if (numOfMines > freeCells) {
    numOfMines = freeCells;
  }
  freeCells -= numOfMines;

  if (numOfSpells > freeCells) {
    numOfSpells = freeCells;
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
  placeItems(field, n, m, FOOD, numOfFood);
  placeItems(field, n, m, POISON, numOfPoison);
  placeItems(field, n, m, MINE, numOfMines);
  placeItems(field, n, m, SPELL, numOfSpells);
}
void printCell(char cell, bool hasShield) {
  switch (cell) {
  case SNAKE_HEAD:
  case SNAKE_BODY:
    if (hasShield) {
      std::cout << "\033[36m";
    }
    break;
  case FOOD:
    std::cout << "\033[32m";
    break;
  case POISON:
    std::cout << "\033[35m";
    break;
  case EXPLOSION:
    std::cout << "\033[33m";
    break;
  case MINE:
  case SNAKE_DEAD:
    std::cout << "\033[31m";
    break;
  case SPELL:
    std::cout << "\033[36m";
    break;
  }
  std::cout << cell << "\033[0m ";
}

void printField(char field[][MAX_WORLD_SIZE], int n, int m, bool hasShield) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      printCell(field[i][j], hasShield);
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

void moveInDirection(char dir, int &x, int &y) {
  switch (dir) {
  case DIR_UP:
    x--;
    break;
  case DIR_DOWN:
    x++;
    break;
  case DIR_LEFT:
    y--;
    break;
  case DIR_RIGHT:
    y++;
    break;
  }
}

bool moveSnake(char field[][MAX_WORLD_SIZE], int snakeX[], int snakeY[],
               int &snakeSize, char dir, int &snakeEnergy, int &snakeLives,
               bool &hasShield) {

  int nextX = snakeX[0], nextY = snakeY[0];
  moveInDirection(dir, nextX, nextY);
  snakeEnergy--;

  if (snakeEnergy <= 0) {
    return false;
  }
  char nextCell = field[nextX][nextY];

  if (nextCell == WALL || nextCell == SNAKE_BODY) {
    return false;
  }

  if (nextCell == MINE) {
    if (!hasShield) {
      return false;
    }
    hasShield = false;
  }

  if (nextCell == SPELL) {
    if (hasShield) {
      snakeLives++;
    } else {
      hasShield = true;
    }
  }

  if (nextCell == POISON) {
    snakeLives--;

    if (snakeLives <= 0) {
      return false;
    }
  }

  if (nextCell == FOOD) {
    snakeSize++;
    snakeEnergy = SNAKE_START_ENERGY;
  } else {
    field[snakeX[snakeSize - 1]][snakeY[snakeSize - 1]] = EMPTY;
  }

  for (int i = snakeSize - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];

    field[snakeX[i]][snakeY[i]] = SNAKE_BODY;
  }

  // Snake Head
  snakeX[0] = nextX;
  snakeY[0] = nextY;
  field[snakeX[0]][snakeY[0]] = SNAKE_HEAD;

  return true;
}

void printUi(int snakeEnergy, int snakeLives) {
  std::cout << "Lives:  ";
  for (int i = 0; i < snakeLives; i++) {
    std::cout << "<3 ";
  }

  std::cout << "\nEnergy: [";
  for (int i = 0; i < SNAKE_START_ENERGY; i++) {
    if (i < snakeEnergy) {
      std::cout << '=';
    } else {
      std::cout << '-';
    }
  }
  std::cout << "] " << snakeEnergy << '/' << SNAKE_START_ENERGY << "\n\n";
}

void drawGame(char field[][MAX_WORLD_SIZE], int n, int m, bool hasShield,
              int snakeEnergy, int snakeLives) {
  clearScreen();
  printUi(snakeEnergy, snakeLives);
  printField(field, n, m, hasShield);
  std::cout << "\nA food, + spell, X poison, * mine\n";
}

void waitMs(int ms) {
  std::cout << std::flush;

  clock_t end = clock() + ms * (CLOCKS_PER_SEC / 1000);
  while (clock() < end) {
  }
}

void animateExplosion(char field[][MAX_WORLD_SIZE], int n, int m, int mineX,
                      int mineY, bool hasShield, int snakeEnergy,
                      int snakeLives) {
  char frame[MAX_WORLD_SIZE][MAX_WORLD_SIZE];

  for (int radius = 0; radius <= EXPLOSION_RADIUS; radius++) {
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
        bool isNearMine = i >= mineX - radius && i <= mineX + radius &&
                          j >= mineY - radius && j <= mineY + radius;

        if (isNearMine && field[i][j] != WALL) {
          frame[i][j] = EXPLOSION;
        } else {
          frame[i][j] = field[i][j];
        }
      }
    }
    drawGame(frame, n, m, hasShield, snakeEnergy, snakeLives);
    waitMs(EXPLOSION_FRAME_MS);
  }
}

void animateDeath(char field[][MAX_WORLD_SIZE], int n, int m, int snakeX[],
                  int snakeY[], int snakeSize, int snakeEnergy,
                  int snakeLives) {
  for (int i = 0; i < snakeSize; i++) {
    field[snakeX[i]][snakeY[i]] = SNAKE_DEAD;
    drawGame(field, n, m, false, snakeEnergy, snakeLives);
    waitMs(DEATH_ANIMATION_MS / snakeSize);
  }
  std::cout << "\nGame over!\n";
}

int main() {
  srand(time(nullptr));

  int n, m;
  int snakeX[MAX_SNAKE_SIZE], snakeY[MAX_SNAKE_SIZE];
  int snakeSize = SNAKE_START_LENGTH, snakeEnergy = SNAKE_START_ENERGY,
      snakeLives = SNAKE_START_LIVES;
  bool hasShield = false;

  inputFieldSize(n, m);
  system("stty -icanon -echo");
  snakeX[0] = ceil((n - 2) / 2.0), snakeY[0] = ceil((m - 2) / 2.0);

  initializeField(field, n, m, snakeX[0], snakeY[0]);

  while (true) {

    drawGame(field, n, m, hasShield, snakeEnergy, snakeLives);

    char dir;
    std::cin >> dir;

    if (dir != 'w' && dir != 'a' && dir != 's' && dir != 'd') {
      std::cout << "Molq vuvedete enda or posokite w, a, s, d ";
      continue;
    }

    int prevSnakeSize = snakeSize;

    int nextX = snakeX[0], nextY = snakeY[0];
    moveInDirection(dir, nextX, nextY);
    bool isNextMine = field[nextX][nextY] == MINE;

    bool isAlive = moveSnake(field, snakeX, snakeY, snakeSize, dir, snakeEnergy,
                             snakeLives, hasShield);

    if (isNextMine && snakeEnergy > 0) {
      animateExplosion(field, n, m, nextX, nextY, hasShield, snakeEnergy,
                       snakeLives);
    }

    if (!isAlive) {
      animateDeath(field, n, m, snakeX, snakeY, snakeSize, snakeEnergy,
                   snakeLives);
      break;
    }

    if (snakeSize > prevSnakeSize) {
      trySpawnFood(field, n, m);
    }
  }
  system("stty icanon echo");
  return 0;
}
