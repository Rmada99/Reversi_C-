#include <stdio.h>
#include <stdlib.h>
#include<conio.h>
#include <iostream>

#define BOARD_WIDTH 8
#define BOARD_HEIGHT 8

//
enum {
	COLOR_NONE = -1,
	COLOR_BLACK=0,
	COLOR_WHITE = 1,
	COLOR_MAX
};

// 方向
enum {
	DIRECTION_UP,
	DIRECTION_UP_LEFT,
	DIRECTION_LEFT,
	DIRECTION_DOWN_LEFT,
	DIRECTION_DOWN,
	DIRECTION_DOWN_RIGHT,
	DIRECTION_RIGHT,
	DIRECTION_UP_RIGHT,
	DIRECTION_MAX
};

// 8方向のベクトル
int directions[][2] = {
	{0,-1},//DIRECTION_UP
	{-1,-1},//DIRECTION_UP_LEFT
	{-1,0},//DIRECTION_LEFT
	{-1,1},//DIRECTION_DOWN_LEFT
	{0,1},//DIRECTION_DOWN
	{1,1},//DIRECTION_DOWN_RIGHT
	{1,0},//DIRECTION_RIGHT
	{1,-1},//DIRECTION_UP_RIGHT
};

char colorName[][5 + 1] = {
	"Black",//COLOR_BLACK
	"White"//COLOR_WHITE
};

int cells[BOARD_HEIGHT][BOARD_WIDTH];

int cursorX, cursorY;
int turn;

// 置けるかどうかの判定(falseのときは置けるかどうかだけ、trueのときは実際に置く)
bool checkCanPut(int _color, int _x, int _y,bool _trueOver) {
	if(cells[_y][_x]!=COLOR_NONE)
		return false;

	// 8方向を見ていく
	for (int i = 0; i < DIRECTION_MAX; i++) {
		int x = _x, y = _y;
		x += directions[i][0];
		y += directions[i][1];
		if(cells[y][x]!=(_color^1))
			continue;

		// その方向に相手の色がある場合はさらにその先を見ていく
		while (1)
		{
			x += directions[i][0];
			y += directions[i][1];

			// 盤面外に出たら終了
			if((x<0)||(x>=BOARD_WIDTH)||(y<0)||(y>=BOARD_HEIGHT))
				break;
			// 置いていないマスがあったら終了
			if(cells[y][x]==COLOR_NONE)
				break;
			// 自分の色があったら終了
			if (cells[y][x] == _color) {
				if (!_trueOver)
					return true;
				// 置く
				int x2 = _x, y2 = _y;
				// その方向にある相手の色を自分の色に変えていく
				while (1) {
					cells[y2][x2] = _color;

					x2 += directions[i][0];
					y2 += directions[i][1];

					if((x2==x)&&(y2==y))
						break;
				}
				break;
			}
		}
	}
	return false;
}

bool checkCanPutAll(int _color) {
	for(int y=0;y<BOARD_HEIGHT;y++)
		for(int x = 0; x < BOARD_WIDTH; x++)
			if (checkCanPut(_color, x, y,false))
				return true;

	return false;
}
void drawBoard() {
	system("cls");
	for (int y = 0; y < BOARD_HEIGHT; y++) {
		for (int x = 0; x < BOARD_WIDTH; x++) {
			if ((x == cursorX) && (y == cursorY))
				printf("◎");
			else {
				switch (cells[y][x]) {
				case COLOR_NONE:	printf("・"); break;
				case COLOR_BLACK:	printf("●"); break;
				case COLOR_WHITE:	printf("○"); break;

				}
			}
		}
		printf("\n");
	}

}
int main()
{
	// 初期化
	for (int y = 0; y < BOARD_HEIGHT; y++) 
		for (int x = 0; x < BOARD_WIDTH; x++)
			cells[y][x] = COLOR_NONE;
	cells[3][3] = cells[4][4]=COLOR_WHITE;
	cells[4][3] = cells[3][4] = COLOR_BLACK;

	// ループ
	bool cantPut = false;
	while(1)
	{
		// 描画
		drawBoard();

		if (cantPut) {
			printf("Can't put\n");
		}
		else {
			printf("%s turn\n", colorName[turn]);
		}

		cantPut = false;

		// 入力
		switch (_getch()) {
		case 'w':cursorY--; break;
		case 's':cursorY++; break;
		case 'a':cursorX--; break;
		case 'd':cursorX++; break;
		default:
			// 置く
			if (!checkCanPut(turn, cursorX, cursorY,false)) {
				cantPut = true;
				break;
			}


			checkCanPut(turn, cursorX, cursorY, true);

			cells[cursorY][cursorX] = turn;
			turn ^= 1;

			if(!checkCanPutAll(turn))
				turn ^= 1;

			break;

		}

		if ((!checkCanPutAll(COLOR_BLACK))&&(!checkCanPutAll(COLOR_WHITE))) {
	
			int count[COLOR_MAX] = {};
			for(int i=0;i<COLOR_MAX;i++)
				for (int y = 0; y < BOARD_HEIGHT; y++) 
					for (int x = 0; x < BOARD_WIDTH; x++) 
						if(cells[y][x]!=COLOR_NONE)
							count[cells[y][x]]++;

			drawBoard();
			for(int i=0;i<COLOR_MAX;i++)
				printf("%s: %d\n", colorName[i], count[i]);

			if(count[COLOR_BLACK]==count[COLOR_WHITE])
				printf("Draw!\n");
			else {
				if (count[COLOR_BLACK] > count[COLOR_WHITE])
					printf("%s\n", colorName[COLOR_BLACK]);
				else
					printf("%s\n", colorName[COLOR_WHITE]);
			}


			_getch();
			break;
		}

	}
}


//参考動画
//https://www.youtube.com/watch?v=cPDCpk9ZhDM