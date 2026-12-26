#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>

#define MAZE_WIDTH 29
#define MAZE_HEIGHT 29

// Enums
typedef enum _Direction
{
	Left,
	Up,
	Right,
	Down
} Direction;

typedef enum _MazeData
{
	Wall,
	Empty,
	Visited,
	Goal
} MazeData;

// Structs
typedef struct _Player
{
	int x;
	int y;
} Player;

// Global variables
const int DIRECTION[4][2] =
{
	{ 0, -2 },
	{ 0, 2 },
	{ -2, 0 },
	{ 2, 0 }
};

int maze[MAZE_HEIGHT][MAZE_WIDTH];

Player player;

// Functions
void Init();
void Update();

// Control Player
void MovePlayer();
void ClearPlayer();
void DrawPlayer();
int CheckCollisionToWall();
void CheckGoal();

// Generate Maze
void ShuffleArray(int array[], int size);
int CheckMazeRange(int x, int y);
void GenerateMaze(int x, int y);
COORD GetRandomCoord();

void Gotoxy(int x, int y);

int main(void)
{
	Init();
	
	int i;
	int j;
	
	COORD startPoint = GetRandomCoord();
	
	memset(maze, Wall, sizeof(maze));
	GenerateMaze(startPoint.X, startPoint.Y);
	
	maze[MAZE_HEIGHT - 2][MAZE_WIDTH - 2] = Goal;
	
	Gotoxy(0, 0);
	
	for (i = 0; i < MAZE_HEIGHT; i++)
	{
		for (j = 0; j < MAZE_WIDTH; j++)
		{
			printf("%s", maze[i][j] == Wall ? "¡á" : maze[i][j] == Goal ? "¡Ú" : "  ");
		}
		
		printf("\n");
	}
	
	DrawPlayer();
	
	while (1)
	{
		Update();
	}
	
	return 0;
}

void Init()
{
	// Set random seed
	srand((unsigned int)time(NULL));
	
	// Setup console
	system("title Random Maze");
	system("mode con cols=60 lines=30");
	
	// Hide cursor
	CONSOLE_CURSOR_INFO consoleCursorInfo;
	
	consoleCursorInfo.bVisible = 0;
	consoleCursorInfo.dwSize = 1;
	
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &consoleCursorInfo);
	
	// Setup global variables
	player.x = 2;
	player.y = 1;
}

void Update()
{
	MovePlayer();
	CheckGoal();
}

void MovePlayer()
{
	if (!_kbhit())
	{
		return;
	}
	
	int key = _getch();
	
	switch (key)
	{
	case 'W':
	case 'w':
		ClearPlayer();
		
		player.y--;
		
		if (CheckCollisionToWall())
		{
			player.y++;
		}
		
		DrawPlayer();
		
		break;
	case 'A':
	case 'a':
		ClearPlayer();
		
		player.x -= 2;
		
		if (CheckCollisionToWall())
		{
			player.x += 2;
		}
		
		DrawPlayer();
		
		break;
	case 'S':
	case 's':
		ClearPlayer();
		
		player.y++;
		
		if (CheckCollisionToWall())
		{
			player.y--;
		}
		
		DrawPlayer();
		
		break;
	case 'D':
	case 'd':
		ClearPlayer();
		
		player.x += 2;
		
		if (CheckCollisionToWall())
		{
			player.x -= 2;
		}
		
		DrawPlayer();
		
		break;
	}
}

void ClearPlayer()
{
	Gotoxy(player.x, player.y);
	printf("  ");
}

void DrawPlayer()
{
	Gotoxy(player.x, player.y);
	printf("¡Û");
}

int CheckCollisionToWall()
{
	return maze[player.y][player.x >> 1] == Wall;
}

void CheckGoal()
{
	if (maze[player.y][player.x >> 1] == Goal)
	{
		system("cls");
		Gotoxy(0, 0);
		printf("GAME END!");
		exit(1);
	}
}

void ShuffleArray(int array[], int size)
{
	int i;
	int ran;
	int temp;
	
	for (i = 0; i < size - 1; i++)
	{
		ran = rand() % (size - i) + i;
		temp = array[i];
		array[i] = array[ran];
		array[ran] = temp;
	}
}

int CheckMazeRange(int x, int y)
{
	return x > 0 && x < MAZE_WIDTH - 1 && y > 0 && y < MAZE_HEIGHT - 1;
}

void GenerateMaze(int x, int y)
{
	int i;
	int nx;
	int ny;
	int directions[4] =
	{
		Up,
		Right,
		Down,
		Left
	};
	
	maze[y][x] = Visited;
	
	ShuffleArray(directions, 4);
	
	for (i = 0; i < 4; i++)
	{
		nx = DIRECTION[directions[i]][0] + x;
		ny = DIRECTION[directions[i]][1] + y;
		
		if (CheckMazeRange(nx, ny) && maze[ny][nx] == Wall)
		{
			GenerateMaze(nx, ny);
			
			if (y != ny)
			{
				maze[(y + ny) >> 1][x] = Empty;
			}
			else
			{
				maze[y][(x + nx) >> 1] = Empty;
			}
			
			maze[ny][nx] = Empty;
		}
	}
}

COORD GetRandomCoord()
{
	int x = rand() % (MAZE_WIDTH - 1) + 1;
	int y = rand() % (MAZE_HEIGHT - 1) + 1;
	
	if (!(x & 1))
	{
		x--;
	}
	if (!(y & 1))
	{
		y--;
	}
	
	return (COORD){ x, y };
}

void Gotoxy(int x, int y)
{
	COORD position = { x, y };
	
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}
