//该文件为函数实现文件
#include"another.h"
using namespace std;
extern RECT tips;

void clearcheckboard()
{
	for (int i = 1; i < 7; i++)
	{
		for (int j = 1; j < 7; j++)
		{
			p[i][j] = 0;
		}
	}
	return;
}

int start(int m)
{
	//m=1玩家先手，m=2玩家后手
	if (m == 1)
	{
		int win = 0;//win用于判断胜负情况
		while (win == 0)
		{
			putboard();
			player();
			win = playerjudge();
			if (win == 1) return 1;
			putboard();
			pc();
			win = pcjudge();
			if (win == 1) return 2;
			if (judgefull() == 1) return 3;
		}
	}
	else
	{
		int win = 0;//win用于判断胜负情况
		while (win == 0)
		{
			putboard();
			pc();
			win = pcjudge();
			if (win == 1) return 2;
			putboard();
			player();
			win = playerjudge();
			if (win == 1) return 1;
			if (judgefull() == 1) return 3;
		}
	}
}

int judgefull()
{
	for (int i = 1; i < 7; i++)
	{
		for (int j = 1; j < 7; j++)
		{
			if (p[i][j] == 0) return 0;
		}
	}
	return 1;
}

void putboard()
{
	for (int i = 1; i < 7; i++)
	{
		for (int j = 1; j < 7; j++)
		{
			if (p[i][j] == 0) printf("   ");
			else if (p[i][j] == 1) printf(" O ");
			else printf(" X ");
			if (j != 6) printf("|");
			else printf("\n-----------------------\n");
		}
	}
}
void player()
{
	int x, y;
	clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
	drawtext(_T("轮到你了"), &tips, DT_CENTER);
	printf("轮到你了，请输入下棋位置的行号列号\n");
	//cin >> x >> y;
	ExMessage locate;
	while (1)
	{
		locate = getmessage(EX_MOUSE);
		if (locate.message == WM_LBUTTONDOWN)
		{
			if (locate.x < 10 || locate.x>370 || locate.y < 10 || locate.y>370)
			{
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("位置不合法"), &tips, DT_CENTER);
				printf("位置不合法\n");
				continue;
			}
			else
			{
				x = (locate.x - 10) / 60 + 1;
				y = (locate.y - 10) / 60 + 1;
			}
			if (p[x][y] != 0)
			{
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("位置不合法"), &tips, DT_CENTER);
				printf("该处已有棋子，请重新输入\n");
				continue;
			}
			else
			{
				break;
			}
		}
	}
	p[x][y] = 1;
	fillcircle(x * 60 - 20, y * 60 - 21, 28);
}

static const int inX[] = { 1,0,1,1 };
static const int inY[] = { 0,1,1,-1 };//权值搜索的移动方向

//权值表
static const int Score[3][6] = {
	{ 0, 0,  0,  0,   0,10000 },//防守2子
	{ 0, 0, 20,100, 500,10000 },//防守1子
	{ 0,20,100,500,2500,10000 } //防守0子
};

void pc()
{
	printf("你的对手已下过，目前棋盘情况如下\n");
	int value[7][7];//value作为权值数组，来判断各空点权值
	for (int i = 1; i < 7; i++)
	{
		for (int j = 1; j < 7; j++)
		{
			value[i][j] = 0;
			if (p[i][j] != 0) continue;
			value[i][j] = max(getScore(i, j, 1),getScore(i, j, 2));
		}
	}
	int xx = 0, yy = 0, pointvalue = 0;
	for (int i = 1; i < 7; i++)
	{
		for (int j = 1; j < 7; j++)
		{
			if (value[i][j] > pointvalue)
			{
				pointvalue = value[i][j];
				xx = i;
				yy = j;
			}
		}
	}
	if (pointvalue == 0)
	{
		for (int i = 1; i < 7; i++)
		{
			for (int j = 1; j < 7; j++)
			{
				if (p[i][j] == 0)
				{
					xx = i;
					yy = j;
				}
			}
		}
	}
	p[xx][yy] = 2;
	setfillcolor(RED);
	fillcircle(xx * 60 - 20, yy * 60 - 21, 28);
	setfillcolor(WHITE);
}
int playerjudge()
{
	int judge = 0;
	judge = judgefive(1);
	return judge;
}
int pcjudge()
{
	int judge = 0;
	judge = judgefive(2);
	return judge;
}
int judgefive(int f)
{
	//首先判断行是否有五子
	for (int i = 1; i < 7; i++)
	{
		int count = 0;
		for (int j = 1; j < 7; j++)
		{
			if (p[i][j] == f) count++;
		}
		if (count == 5)
		{
			if (p[i][1] != f || p[i][6] != f) return 1;
		}
		else if (count == 6) return 1;
		else continue;
	}
	//再判断列
	for (int i = 1; i < 7; i++)
	{
		int count = 0;
		for (int j = 1; j < 7; j++)
		{
			if (p[j][i] == f) count++;
		}
		if (count == 5)
		{
			if (p[1][i] != f || p[6][i] != f) return 1;
		}
		else if (count == 6) return 1;
		else continue;
	}
	//最后判断斜边
	//从左上到右下
	int count = 0;
	for (int i = 1, j = 1; i < 7, j < 7; i++, j++)
	{
		if (p[i][j] == f) count++;
	}
	if (count == 5)
	{
		if (p[1][1] != f || p[6][6] != f) return 1;
	}
	else if (count == 6) return 1;

	count = 0;
	for (int i = 1, j = 2; i < 7, j < 7; i++, j++)
	{
		if (p[i][j] == f) count++;
	}
	if (count == 5) return 1;

	count = 0;
	for (int i = 2, j = 1; i < 7, j < 7; i++, j++)
	{
		if (p[i][j] == f) count++;
	}
	if (count == 5) return 1;
	//从右上到左下
	count = 0;
	for (int i = 1, j = 6; i < 7, j  > 0; i++, j--)
	{
		if (p[i][j] == f) count++;
	}
	if (count == 5)
	{
		if (p[1][6] != f || p[6][1] != f) return 1;
	}
	else if (count == 6) return 1;

	count = 0;
	for (int i = 1, j = 5; i < 7, j > 0; i++, j--)
	{
		if (p[i][j] == f) count++;
	}
	if (count == 5) return 1;

	count = 0;
	for (int i = 2, j = 6; i < 7, j > 0; i++, j--)
	{
		if (p[i][j] == f) count++;
	}
	if (count == 5) return 1;
	//若都不符合，则无五子
	return 0;
}

int getScore( int x, int y, int m)
{
	//返回评分值
	int re = 0;

	//向 [—,|, /, \]四个方向搜索，对应inX，inY
	for (int i = 0; i < 4; ++i) {
		//k记录连子两侧空位的数目（非墙，非敌方落子）
		int k = 0;
		//记录连子的数目，初始值为1因为假设在当前位置落子
		int count = 1;

		//[—,|, /, \]四个方向的正负方向
		for (int j = -1; j < 2; j += 2) {
			int dx = x + j * inX[i];
			int dy = y + j * inY[i];

			//判断是否超出棋盘边界
			while (dx >= 1 && dx < 7 && dy >= 1 && dy < 7) {
				//假如遇到颜色相同的子，count+1，反之则退出循环，并判断此时有无空位
				if (p[dx][dy] == m) {
					++count;
				}
				else {
					if ( m * p[dx][dy] == 0) ++k;
					break;
				}

				dx += j * inX[i];
				dy += j * inY[i];
			}
		}

		//假如连子大于5，使之等于5
		if (count > 5) count = 5;

		//加上该方向所得评分
		re += Score[k][count];
	}

	return re;
}