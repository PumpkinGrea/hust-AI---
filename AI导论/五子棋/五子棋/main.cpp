//菜单功能，负责交互界面
#include"another.h"
using namespace std;
int p[7][7];
int e = 1;
RECT tips = { 390,150,640,170 };
int main()
{
	//可视化棋盘
	initgraph(640, 480, EX_SHOWCONSOLE);
	for (int i = 0; i < 7; i++)
	{
		line(10 + i * 60, 10, 10 + i * 60, 370);
		line(10, 10 + i * 60, 370, 10 + i * 60);
	}
	//棋盘范围，x(10,370)，y(10,370)
	TCHAR gamename[] = _T("五子棋");
	TCHAR authorname[] = _T("author: pumpkingrea");
	TCHAR choosemodel[] = _T("选择开始模式");
	TCHAR first[] = _T("先手开始,白棋");
	TCHAR second[] = _T("后手开始,红棋");
	TCHAR exitbutton[] = _T("退出");
	outtextxy(390, 10, gamename);
	outtextxy(390, 30, authorname);
	//outtextxy(390, 50, choosemodel);
	RECT r1 = { 410,80,550,100 };
	RECT r2 = { 410,110,550,130 };
	RECT exit = { 600,440,640,480 };
	//drawtext(first, &r1, DT_CENTER);
	//drawtext(second, &r2, DT_CENTER);
	//drawtext(exitbutton, &exit, DT_CENTER);
	// 
	//closegraph();

	while (e)
	{
		system("cls");
		/*
		printf("--------------------\n");
		printf("---1.玩家先手开始---\n");
		printf("---2.玩家后手开始---\n");
		printf("---3.退出游戏-------\n");
		printf("--------------------\n");
		printf("请选择游戏模式\n");
		*/
		//cin >> e;
		outtextxy(390, 50, choosemodel);
		drawtext(first, &r1, DT_CENTER);
		drawtext(second, &r2, DT_CENTER);
		drawtext(exitbutton, &exit, DT_CENTER);
		ExMessage m;
		while (1)
		{
			m = getmessage(EX_MOUSE);
			if (m.message == WM_LBUTTONDOWN)
			{
				if (m.x > r1.left && m.x<r1.right && m.y>r1.top && m.y < r1.bottom)
				{
					e = 1;
					break;
				}
				if (m.x > r2.left && m.x<r2.right && m.y>r2.top && m.y < r2.bottom)
				{
					e = 2;
					break;
				}
				if (m.x > exit.left && m.x<exit.right && m.y>exit.top && m.y < exit.bottom)
				{
					e = 3;
					break;
				}
			}
		}
		//清空棋盘和可视化棋子
		clearcheckboard();
		for (int i = 1; i < 7; i++)
		{
			for (int j = 1; j < 7; j++)
			{
				clearcircle(i * 60 - 20, j * 60 - 20, 29);
			}
		}
		//开始
		if (e == 1)
		{
			printf("游戏开始，你是先手，棋子是O\n");
			clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
			drawtext(_T("游戏开始，你是先手，棋子是白"), &tips, DT_CENTER);
			int k=start(1);
			if (k == 1)
			{
				putboard();
				printf("恭喜你赢了!\n");
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("恭喜你赢了"), &tips, DT_CENTER);
				printf("按下任意键返回菜单界面\n");
			}
			else if (k == 2)
			{
				putboard();
				printf("很可惜你输了!\n");
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("很可惜你输了"), &tips, DT_CENTER);
				printf("按下任意键返回菜单界面\n");
			}
			else if (k == 3)
			{
				putboard();
					printf("棋盘已满，平局!\n");
					clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
					drawtext(_T("棋盘已满，平局"), &tips, DT_CENTER);
					printf("按下任意键返回菜单界面\n");
			}
		}
		else if (e == 2)
		{
			printf("游戏开始，你是后手，棋子是O\n");
			clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
			drawtext(_T("游戏开始，你是后手，棋子是红"), &tips, DT_CENTER);
			int k=start(2);
			if (k == 1)
			{
				putboard();
				printf("恭喜你赢了!\n");
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("恭喜你赢了"), &tips, DT_CENTER);
				printf("按下任意键返回菜单界面\n");
			}
			else if (k == 2)
			{
				putboard();
				printf("很可惜你输了!\n");
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("很可惜你输了"), &tips, DT_CENTER);
				printf("按下任意键返回菜单界面\n");
			}
			else if (k == 3)
			{
				putboard();
				printf("棋盘已满，平局!\n");
				clearrectangle(tips.left, tips.top, tips.right, tips.bottom);
				drawtext(_T("棋盘已满，平局"), &tips, DT_CENTER);
				printf("按下任意键返回菜单界面\n");
			}
		}
		else if (e == 3)
		{
			return 0;
		}
	}
	return 0;
}