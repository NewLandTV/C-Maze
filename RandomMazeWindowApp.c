#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <Windows.h>

#define WINDOW_CLASS_NAME TEXT("RandomMazeWindowApp")
#define WINDOW_TITLE TEXT("Random Maze")

#define ALPHA_COLOR RGB(1, 2, 3)
#define PLAYER_COLOR RGB(38, 27, 43)
#define MAZE_WALL_COLOR RGB(182, 231, 222)
#define MAZE_GOAL_COLOR RGB(182, 182, 23)

#define PLAYER_SIZE 54

#define MAZE_WIDTH 35
#define MAZE_HEIGHT 19

// Enums
typedef enum _Direction
{
	Left,
	Up,
	Right,
	Down
} Direction;

typedef enum _Block
{
	Wall,
	Empty,
	Visited,
	Goal
} Block;

// Global variables
const int DIRECTION[4][2] =
{
	{ 0, -2 },
	{ 0, 2 },
	{ -2, 0 },
	{ 2, 0 }
};

Block mazeMap[MAZE_HEIGHT][MAZE_WIDTH];

// Functions
LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

void ShuffleArray(int array[], int size);
int CheckMazeRange(int x, int y);
void GenerateMaze(int x, int y);
COORD GetRandomCoord();

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR args, _In_ int cmdShow)
{
	// Set random seed
	srand((unsigned int)time(NULL));
	
	// Generate random maze
	COORD startPoint = GetRandomCoord();
	
	memset(mazeMap, 0, sizeof(mazeMap));
	GenerateMaze(startPoint.X, startPoint.Y);
	
	mazeMap[MAZE_HEIGHT - 2][MAZE_WIDTH - 2] = Goal;
	
	// Variables
	HWND hWnd;
	MSG message;
	WNDCLASSEX wndClassEx;

	wndClassEx.cbClsExtra = 0;
	wndClassEx.cbSize = sizeof(WNDCLASSEX);
	wndClassEx.cbWndExtra = 0;
	wndClassEx.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wndClassEx.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndClassEx.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
	wndClassEx.hIconSm = LoadIcon(hInstance, IDI_APPLICATION);
	wndClassEx.hInstance = hInstance;
	wndClassEx.lpfnWndProc = WindowProcedure;
	wndClassEx.lpszClassName = WINDOW_CLASS_NAME;
	wndClassEx.lpszMenuName = NULL;
	wndClassEx.style = CS_DBLCLKS | CS_PARENTDC;

	if (!RegisterClassEx(&wndClassEx))
	{
		return 0;
	}

	// Setup window
	int width = GetSystemMetrics(SM_CXSCREEN);
	int height = GetSystemMetrics(SM_CYSCREEN);
	
	hWnd = CreateWindowEx(WS_EX_TOPMOST | WS_EX_LAYERED, WINDOW_CLASS_NAME, WINDOW_TITLE, WS_POPUP, 0, 0, width, height, HWND_DESKTOP, NULL, hInstance, NULL);

	if (hWnd == NULL)
	{
		return 0;
	}
	
	SetLayeredWindowAttributes(hWnd, ALPHA_COLOR, 0, LWA_COLORKEY);
	SetMenu(hWnd, NULL);
	ShowWindow(hWnd, cmdShow);

	// Message loop
	while (GetMessage(&message, NULL, 0, 0))
	{
		TranslateMessage(&message);

		DispatchMessage(&message);
	}

	return message.wParam;
}

LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	// Variables
	static unsigned int x = PLAYER_SIZE;
	static unsigned int y = PLAYER_SIZE;
	
	// Paint
	RECT clientRect;
	HDC hdc;
	HDC hMemoryDC;
	HDC hTempDC;
	PAINTSTRUCT paintStruct;
	HBITMAP hBitmap;
	HBITMAP hOldBitmap;
	HPEN hPen;
	HPEN hOldPen;
	HBRUSH hBrush;
	HBRUSH hOldBrush;

	// Process messages
	switch (message)
	{
	// Get key down events
	case WM_KEYDOWN:
		switch (wParam)
		{
			case 'W':
			case 'w':
				if (y > 0)
				{
					y -= PLAYER_SIZE;
				}
				else
				{
					y = 0;
				}
				
				if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Wall)
				{
					y += PLAYER_SIZE;
				}
				else if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Goal)
				{
					x = PLAYER_SIZE;
					y = PLAYER_SIZE;
					
					// Generate random maze
					COORD startPoint = GetRandomCoord();
					
					memset(mazeMap, 0, sizeof(mazeMap));
					GenerateMaze(startPoint.X, startPoint.Y);
					
					mazeMap[MAZE_HEIGHT - 2][MAZE_WIDTH - 2] = Goal;
				}
				
				InvalidateRect(hWnd, NULL, FALSE);
				
				break;
			case 'A':
			case 'a':
				if (x > 0)
				{
					x -= PLAYER_SIZE;
				}
				else
				{
					x = 0;
				}
				
				if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Wall)
				{
					x += PLAYER_SIZE;
				}
				else if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Goal)
				{
					x = PLAYER_SIZE;
					y = PLAYER_SIZE;
					
					// Generate random maze
					COORD startPoint = GetRandomCoord();
					
					memset(mazeMap, 0, sizeof(mazeMap));
					GenerateMaze(startPoint.X, startPoint.Y);
					
					mazeMap[MAZE_HEIGHT - 2][MAZE_WIDTH - 2] = Goal;
				}
					
				InvalidateRect(hWnd, NULL, FALSE);
				
				break;
			case 'S':
			case 's':
				if (y < 1080 - PLAYER_SIZE)
				{
					y += PLAYER_SIZE;
				}
				else
				{
					y = 1080 - PLAYER_SIZE;
				}
				
				if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Wall)
				{
					y -= PLAYER_SIZE;
				}
				else if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Goal)
				{
					x = PLAYER_SIZE;
					y = PLAYER_SIZE;
					
					// Generate random maze
					COORD startPoint = GetRandomCoord();
					
					memset(mazeMap, 0, sizeof(mazeMap));
					GenerateMaze(startPoint.X, startPoint.Y);
					
					mazeMap[MAZE_HEIGHT - 2][MAZE_WIDTH - 2] = Goal;
				}
				
				InvalidateRect(hWnd, NULL, FALSE);
				
				break;
			case 'D':
			case 'd':
				if (x < 1920 - PLAYER_SIZE)
				{
					x += PLAYER_SIZE;
				}
				else
				{
					x = 1920 - PLAYER_SIZE;
				}
				
				if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Wall)
				{
					x -= PLAYER_SIZE;
				}
				else if (mazeMap[y / PLAYER_SIZE][x / PLAYER_SIZE] == Goal)
				{
					x = PLAYER_SIZE;
					y = PLAYER_SIZE;
					
					// Generate random maze
					COORD startPoint = GetRandomCoord();
					
					memset(mazeMap, 0, sizeof(mazeMap));
					GenerateMaze(startPoint.X, startPoint.Y);
					
					mazeMap[MAZE_HEIGHT - 2][MAZE_WIDTH - 2] = Goal;
				}
				
				InvalidateRect(hWnd, NULL, FALSE);
				
				break;
				
			// If press to escape key, show quit the game popup.
			case 0x1b:
			{
				MessageBeep(MB_YESNO);
				
				int result = MessageBox(hWnd, TEXT("종료하시겠습니까?"), TEXT("정보"), MB_YESNO | MB_ICONQUESTION);
	
				if (result == IDYES)
				{
					DestroyWindow(hWnd);
				}
			}
		}

		break;
	case WM_PAINT:
	{
		int i;
		int j;
		
		// Double buffering begin process
		GetClientRect(hWnd, &clientRect);

		hdc = BeginPaint(hWnd, &paintStruct);
		hMemoryDC = CreateCompatibleDC(hdc);
		hBitmap = CreateCompatibleBitmap(hdc, clientRect.right, clientRect.bottom);
		hOldBitmap = (HBITMAP)SelectObject(hMemoryDC, hBitmap);

		PatBlt(hMemoryDC, 0, 0, clientRect.right, clientRect.bottom, BLACKNESS);

		hTempDC = hdc;
		hdc = hMemoryDC;
		hMemoryDC = hTempDC;

		// Draw background
		hPen = CreatePen(PS_SOLID, 3, ALPHA_COLOR);
		hOldPen = (HPEN)SelectObject(hdc, hPen);
		hBrush = CreateSolidBrush(ALPHA_COLOR);
		hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
		
		Rectangle(hdc, 0, 0, clientRect.right, clientRect.bottom);
		SelectObject(hdc, hOldPen);
		SelectObject(hdc, hOldBrush);
		DeleteObject(hPen);
		DeleteObject(hBrush);
		
		// Draw map
		hPen = CreatePen(PS_SOLID, 3, MAZE_WALL_COLOR);
		hOldPen = (HPEN)SelectObject(hdc, hPen);
		hBrush = CreateSolidBrush(MAZE_WALL_COLOR);
		hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
		
		for (i = 0; i < MAZE_WIDTH; i++)
		{
			for (j = 0; j < MAZE_HEIGHT; j++)
			{
				if (mazeMap[j][i] == Wall)
				{
					Rectangle(hdc, i * PLAYER_SIZE, j * PLAYER_SIZE, i * PLAYER_SIZE + PLAYER_SIZE, j * PLAYER_SIZE + PLAYER_SIZE);
				}
				else if (mazeMap[j][i] == Goal)
				{
					SelectObject(hdc, hOldPen);
					SelectObject(hdc, hOldBrush);
					DeleteObject(hPen);
					DeleteObject(hBrush);
					
					hPen = CreatePen(PS_SOLID, 3, MAZE_GOAL_COLOR);
					hOldPen = (HPEN)SelectObject(hdc, hPen);
					hBrush = CreateSolidBrush(MAZE_GOAL_COLOR);
					hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
					
					Ellipse(hdc, i * PLAYER_SIZE, j * PLAYER_SIZE, i * PLAYER_SIZE + PLAYER_SIZE, j * PLAYER_SIZE + PLAYER_SIZE);
					SelectObject(hdc, hOldPen);
					SelectObject(hdc, hOldBrush);
					DeleteObject(hPen);
					DeleteObject(hBrush);
					
					hPen = CreatePen(PS_SOLID, 3, MAZE_WALL_COLOR);
					hOldPen = (HPEN)SelectObject(hdc, hPen);
					hBrush = CreateSolidBrush(MAZE_WALL_COLOR);
					hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
				}
			}
		}
		
		SelectObject(hdc, hOldPen);
		SelectObject(hdc, hOldBrush);
		DeleteObject(hPen);
		DeleteObject(hBrush);
		
		// Draw player
		hPen = CreatePen(PS_SOLID, 3, PLAYER_COLOR);
		hOldPen = (HPEN)SelectObject(hdc, hPen);
		hBrush = CreateSolidBrush(PLAYER_COLOR);
		hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
		
		Rectangle(hdc, x, y, x + PLAYER_SIZE, y + PLAYER_SIZE);
		SelectObject(hdc, hOldPen);
		SelectObject(hdc, hOldBrush);
		DeleteObject(hPen);
		DeleteObject(hBrush);

		// Double buffering end process
		hTempDC = hdc;
		hdc = hMemoryDC;
		hMemoryDC = hTempDC;

		GetClientRect(hWnd, &clientRect);
		BitBlt(hdc, 0, 0, clientRect.right, clientRect.bottom, hMemoryDC, 0, 0, SRCCOPY);
		SelectObject(hMemoryDC, hOldBitmap);
		DeleteObject(hOldBitmap);
		DeleteDC(hMemoryDC);
		EndPaint(hWnd, &paintStruct);

		break;
	}

	// Release
	case WM_DESTROY:
		PostQuitMessage(0);

		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}

	return 0;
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
	
	mazeMap[y][x] = Visited;
	
	ShuffleArray(directions, 4);
	
	for (i = 0; i < 4; i++)
	{
		nx = DIRECTION[directions[i]][0] + x;
		ny = DIRECTION[directions[i]][1] + y;
		
		if (CheckMazeRange(nx, ny) && mazeMap[ny][nx] == Wall)
		{
			GenerateMaze(nx, ny);
			
			if (y != ny)
			{
				mazeMap[(y + ny) >> 1][x] = Empty;
			}
			else
			{
				mazeMap[y][(x + nx) >> 1] = Empty;
			}
			
			mazeMap[ny][nx] = Empty;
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
