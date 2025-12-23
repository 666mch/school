#include <opencv2/core/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/core/utils/logger.hpp>
#define _CRT_SECURE_NO_DEPRECATE
#pragma warning( disable : 4996)

using namespace cv;
using namespace std;

#define maxSize 20					//学校景点数量
#define INF 32767					//INF表示无穷大
int d[30];
int visited[50];
int shortest[maxSize][maxSize];//定义全局变量存储最小路径 
int pathh[maxSize][maxSize]; //定义存储路径

typedef struct {					//学校景点类型定义
	int number;						//景点编号
	char spot[50];					//景点名称
}vertexType;

typedef struct {					//图的定义
	int edges[maxSize][maxSize];	//邻接矩阵
	int vertexNum, edgeNum;			//定义顶点数和路线数量
	vertexType ver[maxSize];		//顶点定义
}Mgraph;

void creatMgraph(Mgraph& G) {		//邻接矩阵的创建
	G = *(Mgraph*)malloc(sizeof(Mgraph));	//申请空间
	int i, j, k = 0;
	G.vertexNum = 10;
	FILE* fp1;
	fp1 = fopen("D:/mingw/keshe/BH.txt", "r");		//从文件中读取学校景点信息
	i = 1;
	while (!feof(fp1))
	{
		G.ver[i].number = i;
		fscanf(fp1, "%s", &G.ver[i].spot);	//将文件中的学校景点信息存入景点数组中
		i++;
	}
	fclose(fp1);

	for (i = 1; i <= G.vertexNum; i++)		//初始化邻接矩阵
		for (j = 1; j <= G.vertexNum; j++)
		{
			G.edges[i][j] = INF;
			G.edges[j][i] = INF;
		}
	G.edges[1][2] = G.edges[2][1] = 500;	//各景点间权值赋值
	G.edges[1][5] = G.edges[5][1] = 450;
	G.edges[1][9] = G.edges[9][1] = 200;
	G.edges[2][10] = G.edges[10][2] = 250;
	G.edges[3][5] = G.edges[5][3] = 180;
	G.edges[3][6] = G.edges[6][3] = 350;
	G.edges[3][4] = G.edges[4][3] = 220;
	G.edges[3][10] = G.edges[10][3] = 400;
	G.edges[4][6] = G.edges[6][4] = 150;
	G.edges[4][7] = G.edges[7][4] = 100;
	G.edges[5][9] = G.edges[9][5] = 280;
	G.edges[7][10] = G.edges[10][7] = 130;
	G.edges[8][9] = G.edges[9][8] = 100;
}

void allSpots() {
	printf("                                   ------北华大学北校区校园景点-------------");
	printf("\n\n");
	printf("                      1.综合楼  2.第三教学楼  3.第一教学楼  4.运动场  5.第二教学楼\n ");
	printf("                      6.网球馆  7.篮球场  8.工程训练中心  9.三食堂  10.金工实验室\n");
}

int locatevet(Mgraph& G, int v)	//查询景点在图中的序号
{
	int i;
	for (i = 0; i <= G.vertexNum; i++)
		if (v == G.ver[i].number) return i;//找到返回顶点i
	printf("未查询到编号为%d的校园景点\n", v);
	return -1;//未找到
}

void path(Mgraph& G, int l, int n, int k)	//查询路径
{
	int s, t = k + 1; int length = 0;//t用于存储路径上下一顶点对应的d[]数组元素的下标
	if (d[k] == n && k < 11)        //若d[k]是终点且景点个数<11，则输出该路径
	{
		for (s = 0; s < k; s++)
		{
			length = length + G.edges[d[s]][d[s + 1]];
		}

		for (s = 0; s < k; s++)  //输出该路径，s=0时为起点m
		{
			printf("%d%s--->", d[s], G.ver[d[s]].spot);
		}
		printf("%d%s  ", d[s], G.ver[d[s]].spot); //输出最后一个顶点
		printf("总路线长为%d米\n\n", length);

	}
	else
	{
		s = 1;
		while (s <= G.vertexNum)   //从第m个顶点，访问所有顶点是否有路径
		{
			if ((G.edges[d[k]][s] < INF) && (visited[s] == 0))  //顶点有边且未被访问
			{
				visited[s] = 1;
				d[k + 1] = s;      //存储顶点编号
				path(G, l, n, t);
				visited[s] = 0;    //将找到的路径上的顶点的访问标志重新设置为，便于探究新的路径
			}
			s++;              //试验下一顶点s开始是否有到终点的路径；
		}
	}
}

int allpath(Mgraph& G)	//查询两景点的所有路径
{
	allSpots();
	int k, i, j, l, n;
	printf("\n\n请输入您想要查询的两个景点的编号：\n\n");
	scanf("%d%d", &i, &j); printf("\n\n");

	l = locatevet(G, i);//locatevet 确定该顶点是否存在。若存在，返回该顶点编号。 
	n = locatevet(G, j);
	d[0] = l;           //路径起点l(字母).(d[]数组为全局变量)
	for (k = 0; k < G.vertexNum; k++)
		visited[k] = 0;
	visited[l] = 1;
	printf("景点%d到景点%d的所有路径有：\n", i, j);
	path(G, l, n, 0);
	return 1;
}

void shortestpath(Mgraph& G)			//起始景点到其他所有景点最短路径
{
	allSpots();
	int v0, v, w, k = 1, min, t, p;
	int final[maxSize];                //final[w]=1表示已经求得顶点V0到Vw的的最短路径
	int Pathside[maxSize];             //用于存储最短路径下标的数组
	int ShortPathwet[maxSize];         //用于存储到各点最短路径的权值和
	printf("\n请输入起始景点的编号：");
	scanf_s("%d", &v0);
	printf("\n\n");
	while (v0 <= 0 || v0 > G.vertexNum)   //判断是否输入正确
	{
		printf("\n您输入的景点编号不存在\n");
		printf("请重新输入：");
		scanf_s("%d", &v0);
	}
	for (v = 1; v <= G.vertexNum; v++)  //数组初始化
	{
		final[v] = 0;                //全部顶点初始化为未找到路径
		ShortPathwet[v] = G.edges[v0][v];   //将与v0有连线的路径加上权值
		Pathside[v] = 0;         //初始化路径数组为0
	}
	ShortPathwet[v0] = 0;
	final[v0] = 1;
	//Dijkstr算法主体
	for (v = 1; v <= G.vertexNum; v++)
	{
		min = INF;
		for (w = 1; w <= G.vertexNum; w++)//找出离当前指向顶点最近的点
		{
			if (!final[w] && ShortPathwet[w] < min)//未被访问且存在边
			{
				k = w;
				min = ShortPathwet[w];
			}
		}
		final[k] = 1;//将找到的离当前顶点最近的置1
		//修正
		for (w = 1; w <= G.vertexNum; w++)
		{
			if (!final[w] && (min + G.edges[k][w] < ShortPathwet[w]))
			{
				ShortPathwet[w] = min + G.edges[k][w];//修改当前最优路径长度
				Pathside[w] = k;//存放前驱结点
			}
		}
	}
	printf("景点%d到其余景点最短路径为:\n", v0);
	printf("\n");
	//打印最短路径
	for (t = 1; t <= G.vertexNum; t++)
	{
		p = t;
		if (t != v0)
		{
			printf("%d%s", t, G.ver[t].spot);
			for (w = 1; w <= G.vertexNum; w++)
			{
				if (Pathside[p] != 0)
				{
					printf("<--%d%s", Pathside[p], G.ver[Pathside[p]].spot);
					p = Pathside[p];
				}
			}
			printf("<--%d%s", v0, G.ver[v0].spot);
			printf("\n总路线长为%d米\n\n", ShortPathwet[t]);
		}
	}
}

void twoShortestPath(Mgraph& G)			//两景点间最短路径
{
	allSpots();
	int v0, v, w, k = 1, min, t, p;
	int final[maxSize];//final[w]=1表示已经求得顶点V0到Vw的的最短路径
	int Pathside[maxSize];//用于存储最短路径下标的数组
	int ShortPathwet[maxSize];//用于存储到各点最短路径的权值和
	printf("\n请输入起始景点的编号：");
	scanf_s("%d", &v0);
	printf("\n请输入目标景点的编号");
	int z;
	scanf_s("%d", &z);
	printf("\n\n");
	while (v0 <= 0 || v0 > G.vertexNum)//判断是否输入正确
	{
		printf("\n您输入的景点编号不存在\n");
		printf("请重新输入：");
		scanf_s("%d", &v0);
	}
	for (v = 1; v <= G.vertexNum; v++)//数组初始化
	{
		final[v] = 0;//全部顶点初始化为未找到路径
		ShortPathwet[v] = G.edges[v0][v];//将与v0有连线的路径加上权值
		Pathside[v] = 0;//初始化路径数组为0
	}
	ShortPathwet[v0] = 0;
	final[v0] = 1;
	//Dijkstr算法主体
	for (v = 1; v <= G.vertexNum; v++)
	{
		min = INF;
		for (w = 1; w <= G.vertexNum; w++)//找出离当前指向顶点最近的点
		{
			if (!final[w] && ShortPathwet[w] < min)//未被访问且存在边
			{
				k = w;
				min = ShortPathwet[w];
			}
		}
		final[k] = 1;        //将找到的离当前顶点最近的置1
		//修正
		for (w = 1; w <= G.vertexNum; w++)
		{
			if (!final[w] && (min + G.edges[k][w] < ShortPathwet[w]))
			{
				ShortPathwet[w] = min + G.edges[k][w];   //修改当前最优路径长度
				Pathside[w] = k;         //存放前驱结点
			}
		}
	}
	printf("景点%d到景点%d间最短路径为:\n", v0, z);
	printf("\n\n");
	//打印最短路径
	for (t = 1; t <= G.vertexNum; t++)
	{
		p = t;
		if (t == z)					//仅仅输出目标景点的最短路径
		{
			printf("%d%s", t, G.ver[t].spot);
			for (w = 1; w <= G.vertexNum; w++)
			{
				if (Pathside[p] != 0)
				{
					printf("<--%d%s", Pathside[p], G.ver[Pathside[p]].spot);
					p = Pathside[p];
				}
			}
			printf("<--%d%s", v0, G.ver[v0].spot);
			printf("\n总路线长为%d米\n\n", ShortPathwet[t]);
		}
	}
}

void zhongzShort(Mgraph& G) {			//中转景点最少
	allSpots();
	int v0, v, w, k = 1, min, t, p;
	int final[maxSize];					//final[w]=1表示已经求得顶点V0到Vw的的最短路径
	int Pathside[maxSize];				//用于存储最短路径下标的数组
	int ShortPathwet[maxSize];			//用于存储到各点最短路径的权值和
	printf("\n请输入起始景点的编号：");
	scanf_s("%d", &v0);
	printf("\n请输入目标景点的编号");
	int z;
	scanf_s("%d", &z);
	printf("\n\n");
	while (v0 <= 0 || v0 > G.vertexNum)//判断是否输入正确
	{
		printf("\n您输入的景点编号不存在\n");
		printf("请重新输入：");
		scanf_s("%d", &v0);
	}
	for (v = 1; v <= G.vertexNum; v++)//数组初始化
	{
		final[v] = 0;				//全部顶点初始化为未找到路径
		if (G.edges[v0][v] == INF)
		{
			ShortPathwet[v] = INF;
		}
		else
		{
			ShortPathwet[v] = 1;	//将各景点间的权值视为1
		}
		Pathside[v] = 0;			//初始化路径数组为0
	}
	ShortPathwet[v0] = 0;
	final[v0] = 1;
	//Dijkstr算法主体
	for (v = 1; v <= G.vertexNum; v++)
	{
		min = INF;
		for (w = 1; w <= G.vertexNum; w++)	//找出离当前指向顶点最近的点
		{
			if (!final[w] && ShortPathwet[w] < min)	//未被访问且存在边
			{
				k = w;
				min = ShortPathwet[w];
			}
		}
		final[k] = 1;						//将找到的离当前顶点最近的置1
		//修正
		for (w = 1; w <= G.vertexNum; w++)
		{
			if (G.edges[k][w] != INF)
			{
				if (!final[w] && (min + G.edges[k][w] < ShortPathwet[w]))
				{
					ShortPathwet[w] = min + 1;//修改当前最优路径长度
					Pathside[w] = k;//存放前驱结点
				}
			}
		}
	}
	printf("景点%d到景点%d中转最少路径为:\n", v0, z);
	printf("\n\n");
	for (t = 1; t <= G.vertexNum; t++)
	{
		p = t;
		if (t == z)					//仅仅输出目标景点
		{
			printf("%d%s", t, G.ver[t].spot);
			for (w = 1; w <= G.vertexNum; w++)
			{
				if (Pathside[p] != 0)
				{
					printf("<--%d%s", Pathside[p], G.ver[Pathside[p]].spot);
					p = Pathside[p];
				}
			}
			printf("<--%d%s", v0, G.ver[v0].spot);
			printf("\n需要中转%d个景点\n\n", ShortPathwet[t]);
		}
	}
}

int minEdge(int* low, int n) {			//寻找最短边的邻接点
	int i, j, min;
	min = INF;						//将最小值设为极大
	j = 1;
	for (i = 1; i <= n; i++)

		if (low[i] < min && low[i] != 0)
		{
			min = low[i];
			j = i;
		}
	return j;
}


void Prim(Mgraph& G) {			//假设从顶点v出发
	allSpots();
	printf("请输入起始景点:");
	int v;
	scanf_s("%d", &v);
	int weight = 0;
	int i, j, k;
	int adjvex[maxSize], lowcost[maxSize];
	for (i = 1; i <= G.vertexNum; i++)		//初始化辅助数组
	{
		lowcost[i] = G.edges[v][i];
		adjvex[i] = v;
	}
	lowcost[v] = 0;							//将顶点v加入集合U
	for (k = 1; k < G.vertexNum; k++)		//迭代n-1次
	{
		j = minEdge(lowcost, G.vertexNum);	//寻找最短边的邻接点
		printf("  (%d,%d)%d  ", adjvex[j], j, lowcost[j]);
		weight += lowcost[j];				//权值累计
		lowcost[j] = 0;						//将顶点j加入集合U
		for (i = 1; i <= G.vertexNum; i++)
		{
			if (G.edges[i][j] < lowcost[i] && G.edges[i][j] != 0)
			{
				lowcost[i] = G.edges[i][j];
				adjvex[i] = j;
			}
		}
	}
	printf("\n");
	printf("校园景点间总路程为%d", weight);
}


void schoolMap() {					//学校地图
	cv::utils::logging::setLogLevel(utils::logging::LOG_LEVEL_SILENT);//不再输出日志
	printf("欢迎参观北华大学校园地图\n");
	Mat img = imread("D:/mingw/keshe/all.jpg");
	imshow("ImageOpenTest", img);
	waitKey(0);
}

void menu()							//菜单主页
{
	printf(" ┌──────────────────────────────────────────────────────┐\n");
	printf(" │ ╭ ═══════════════════════════════════════════════ ╮  │\n");
	printf(" │ ││        欢 迎 使 用 校 园 导 游 系 统          ││  │\n");
	printf(" │ ╰ ═══════════════════════════════════════════════ ╯  │\n");
	printf(" │                      欢迎来到                        │\n");
	printf(" │                      北华大学                        │\n");
	printf(" │                     菜 单 选 择                      │\n");
	printf(" │  *************************************************** │\n");
	printf(" │  *  1.主页                **   2.校园地图          * │\n");
	printf(" │  *************************************************** │\n");
	printf(" │  *  3.景点简介            **   4.游览线路查询      * │\n");
	printf(" │  *************************************************** │\n");
	printf(" │  *  5.两景点间最短路径    **   6.各景点间最短路径  * │\n");
	printf(" │  *************************************************** │\n");
	printf(" │  *  7.中转景点最少        **   8.景点连通最短路程  * │\n");
	printf(" │  *****************   0.退出主页   ****************** │\n");
	printf(" │  *************************************************** │\n");
	printf(" └──────────────────────────────────────────────────────┘\n");
}

void user();
void introduction() {								//景点介绍
	cv::utils::logging::setLogLevel(utils::logging::LOG_LEVEL_SILENT);//不再输出日志
	int choice = 0;
	do
	{
		allSpots();
		printf("请输入你想查看的景点编号或者按0返回主页\n");
		scanf_s("%d", &choice);
		switch (choice)
		{
		case 1: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 2: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break;
		}
		case 3: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 4: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 5: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 6: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 7: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 8: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 9: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 10: {system("cls");
			Mat img = imread("D:/mingw/keshe/all.jpg");
			imshow("ImageOpenTest", img);
			waitKey(0);
			break; }
		case 0:  system("cls"); user();
			break;
		default:
			printf("编号输入错误，请重新输入\n");
			break;
		}
	} while (choice);
}

void user()
{
	Mgraph G;
	creatMgraph(G);
	menu();
	int choice = 0;
	do {
		printf("请输入你选择的功能(选择1返回主页)：");
		scanf_s("%d", &choice);
		switch (choice)
		{
		case 1:system("cls"); menu(); break;
		case 2:system("cls"); schoolMap(); break;
		case 3:system("cls"); introduction(); break;
		case 4:system("cls"); allpath(G); break;
		case 5:system("cls"); twoShortestPath(G); break;
		case 6:system("cls"); shortestpath(G); break;
		case 7:system("cls"); zhongzShort(G); break;
		case 8:system("cls"); Prim(G); break;
		case 0:system("cls"); printf("谢谢使用\n"); break;
		default:printf("未找到该功能，请输入有效选项！\n"); break;
		}
	} while (choice);
}

int main() {

	user();
}
