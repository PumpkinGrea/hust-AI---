//函数声明及基础结构
#include<iostream>
#include<stdlib.h>

#include<graphics.h>

extern int p[7][7];//按要求生成6*6空棋盘，初始为0，玩家棋子为1，电脑棋子为2


void clearcheckboard();//清空棋盘
void putboard();//可视化输出棋盘当前数据
int judgefull();//判断棋盘是否已经下满
int start(int m);//开始对局，m为先后手参数,返回值代表胜负数据
void player();//玩家下棋
void pc();//pc下棋
int playerjudge();//判断玩家是否获胜
int pcjudge();//判断电脑是否获胜
int judgefive(int f);//判断是否有五个棋子相连
int getScore(int x, int y, int m);//权值判断函数