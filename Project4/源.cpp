//?
#include <graphics.h>		
#include <conio.h>
#include <time.h>
#include<stdio.h>

const int BLOCK_SIZE = 70;
const int MARGIN_SIZE = 30;
const int WINDOW_WIDTH = BLOCK_SIZE * 9 + MARGIN_SIZE * 2;
const int WINDOW_HEIGHT = BLOCK_SIZE * 9 + MARGIN_SIZE * 2 + 120;

ExMessage msg = {};//空结构体
int snake_x = 2;
int snake_y = 3;
int dir = 3;
int length = 3;

int isEating = 0;
int map[9][9];

int shouldOver = 0;


void InnerBorder()
{
	setcolor(WHITE);
	setlinestyle(PS_SOLID, 1);
	for (int i = 0; i < 9; ++i)
	{
		line(30 + 70 * i, 30, 30 + 70 * i, 660);
		line(30, 30 + 70 * i, 660, 30 + 70 * i);
	}
}
void OuterBorder()
{
	setcolor(BLACK);
	setlinestyle(PS_SOLID, 3);
	line(30, 30, 660, 30);
	line(30, 30, 30, 660);
	line(30, 660, 660, 660);
	line(660, 30, 660, 660);
}

void Scoreboard()
{
	setcolor(BLACK);
	setlinestyle(PS_SOLID, 1);
	fillrectangle(
		250,
		700,
		440,
		770
	);
}

//void counter()
//{
//	int i;
//	
//}
void InitMap()
{
	for (int i = 0; i < 9; ++i)
	{
		for (int j = 0; j < 9; ++j)
		{
			map[i][j] = -1;
		}
	}

	map[snake_y][snake_x] = 1;
	map[3][1] = 2;
	map[3][0] = 3;

	map[2][6] = 0;
}

void DrawRect(int x, int y, COLORREF color)
{
	setcolor(color);
	setfillcolor(color);
	fillrectangle
	(
		x * BLOCK_SIZE + MARGIN_SIZE + 6,
		y * BLOCK_SIZE + MARGIN_SIZE + 6,
		x * BLOCK_SIZE + BLOCK_SIZE + MARGIN_SIZE - 6,
		y * BLOCK_SIZE + BLOCK_SIZE + MARGIN_SIZE - 6
	);
}

void UpdateMap()
{
	for (int y = 0; y < 9; ++y)
	{
		for (int x = 0; x < 9; ++x)
		{
			if (map[y][x] == 0)
			{
				DrawRect(x, y, RGB(163, 162, 88));
			}
			else if (map[y][x] > 0)
			{
				DrawRect(x, y, RGB(74, 100, 144));
			}
			else
			{
				DrawRect(x, y, WHITE);
			}
		}
	}
}

void SpawnFood()
{
	int x, y;
	do
	{
		x = rand() % 9;
		y = rand() % 9;
	}
	/*while (map[y][x] != -1);*/
	while (map[y][x] != -1);
	map[y][x] = 0;
}
void UpdateSnake()
{
	int next_x = snake_x;
	int next_y = snake_y;

	switch (dir)
	{
	case 0: next_y--; break;
	case 1: next_x--; break;
	case 2: next_y++; break;
	case 3: next_x++; break;
	}
	if (next_x < 0 || next_x >= 9 || next_y < 0 || next_y >= 9 || map[next_y][next_x]>0)
	{
		shouldOver = 1;
		return;
	}

	isEating = (map[next_y][next_x] == 0);
	if (isEating)
	{
		length++;
		int i;
		/*i++;*/
		//printf("\b\b%d%d", i / 10, i % 10);
		SpawnFood();
	}

	if (!isEating)
	{
		for (int y = 0; y < 9; ++y)
			for (int x = 0; x < 9; ++x)
			{
				if (map[y][x] == length)
					map[y][x] = -1;
			}
	}
	for (int y = 0; y < 9; ++y)
		for (int x = 0; x < 9; ++x)
		{
			if (map[y][x] > 0)
				map[y][x]++;
		}
	snake_x = next_x;
	snake_y = next_y;
	map[snake_y][snake_x] = 1;

}
void GetInput()//接受一个输入看是哪个键
{

	if (peekmessage(&msg, EM_KEY))//获取每一帧的消息//有没有关于按键的事件
	{
		if (msg.message == WM_KEYDOWN)//如果事件是一个按键被按下去了
		{

			switch (msg.vkcode)
			{
			case VK_UP://键码
				if (dir != 2) dir = 0;//dir是全局变量//不希望蛇头进行180度的转向
				break;
			case VK_LEFT:
				if (dir != 3) dir = 1;
				break;
			case VK_DOWN:
				if (dir != 0) dir = 2;
				break;
			case VK_RIGHT:
				if (dir != 1) dir = 3;
				break;
			default:
				break;
			}
		}
	}
}

void UpdateScore()
{
	settextcolor(BLACK);
	char str[60];
	settextstyle(30, 0, "微软雅黑");
	sprintf_s(str, 60, "score:%d", length - 3);
	outtextxy(310, 730, str);
}

void InitGame()
{
	initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
	setbkcolor(RGB(255, 255, 255));
	cleardevice();
	OuterBorder();
	InnerBorder();
	Scoreboard();
	InitMap();
	srand((unsigned int)time(NULL));
}
int main()
{
	InitGame();
	while (!shouldOver)//!shouldOver)
	{
		BeginBatchDraw();
		Sleep(200);
		GetInput();
		UpdateSnake();
		UpdateScore();
		UpdateMap();
		EndBatchDraw();
		// 按esc退出
		if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE) break;
	}
	closegraph();
	return 0;
}