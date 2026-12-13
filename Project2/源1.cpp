#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<string.h>
#define max 100
struct student
{
	int id;
	float score;
	char name[20];
};
struct scorelist
{
	struct student data[max];
	int length;
};
int insret(struct scorelist* l, int i, int id, float score, const char* name)
{
	int j;
	if (i<0||i>l->length)
	{
		return 0;
	}
	if (l->length>=max)
	{
		return 0;
	}
	for ( j = l->length-1; j >=i; j--)
	{
		l->data[j + 1] = l->data[j];
	}
	l->data[i].id = id;
	l->data[i].score = score;
	strcpy(l->data[i].name, name);
	l->length++;
	return 1;
}
int main()
{
	struct scorelist l;
	int i;
	l.length = 3;
	l.data[0].id = 1001, l.data[0].score = 87.4, strcpy(l.data[0].name, "张三");
	l.data[1].id = 1002, l.data[1].score = 78.8, strcpy(l.data[1].name, "李四");
	l.data[2].id = 1003, l.data[2].score = 89.2, strcpy(l.data[2].name, "王五");
	printf("插入前：");
	for ( i = 0; i < l.length; i++)
	{
		printf("%d ", l.data[i].id);
	}
	insret(&l, 1,1004, 78.2, "赵六");
	printf("插入后:");
	for ( i = 0; i < l.length; i++)
	{
		printf("%d ", l.data[i].id);
	}
	return 0;
}