#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<string.h>
#define max 100
struct student
{
	float score;
	int id;
	char name[20];
};
struct scorelist
{
	struct student data[max];
		int length;
};
int addstudent(struct scorelist* l, int id, float score, const char* name)
{
	if (l->length>=max)
	{
		return 0;
	}
	l -> data[l->length].id = id;
	strcpy(l->data[l->length].name, name);
	l->data[l->length].score = score;
	l->length++;
	return 1;
}
int main()
{
	struct scorelist l;
	int i;
	l.length = 0;
	addstudent(&l, 1001, 85.5, "张三");
	addstudent(&l, 1002, 92.00, "李四");
	addstudent(&l, 1003, 88.5, "王五");
	for ( i = 0; i < l.length; i++)
	{
		printf("%d %f %s\n", l.data[i].id, l.data[i].score, l.data[i].name);
	}

	return 0;
}