#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>

#define MAZE_WIDTH 79
#define MAZE_HEIGHT 35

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
	Visited
} MazeData;

// Global variables
const int DIRECTION[4][2] =
{
	{ 0, -2 },
	{ 0, 2 },
	{ -2, 0 },
	{ 2, 0 }
};

int maze[MAZE_HEIGHT][MAZE_WIDTH];

// Functions
void Init();
void ShuffleArray(int array[], int size);
int CheckMazeRange(int x, int y);
void GenerateMaze(int x, int y);
COORD GetRandomCoord();

int main(void)
{
	Init();
	
	int i;
	int j;
	
	COORD startPoint = GetRandomCoord();
	
	memset(maze, Wall, sizeof(maze));
	GenerateMaze(startPoint.X, startPoint.Y);
	
	for (i = 0; i < MAZE_HEIGHT; i++)
	{
		for (j = 0; j < MAZE_WIDTH; j++)
		{
			printf("%s", maze[i][j] == Wall ? "бс" : "  ");
		}
		
		printf("\n");
	}
	
	return 0;
}

void Init()
{
	// Set random seed
	srand((unsigned int)time(NULL));
	
	// Setup console
	system("title Maze Generate");
	system("mode con cols=160 lines=40");
	
	// Hide cursor
	CONSOLE_CURSOR_INFO consoleCursorInfo;
	
	consoleCursorInfo.bVisible = 0;
	consoleCursorInfo.dwSize = 1;
	
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &consoleCursorInfo);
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
