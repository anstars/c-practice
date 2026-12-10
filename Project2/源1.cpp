#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
int main()
{
	int a,b;
	printf("输入两个整数：");
	scanf_s("%d %d", &a,&b);
	printf("%d\n", a, b);
	return 0;
}