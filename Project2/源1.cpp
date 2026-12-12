#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<string.h>
#define max 100
struct student
{
	int id;
	float score;
	char name;
};
struct idlist
{
	struct student data[max];
    int length;
};
int findbyid(struct idlist* l, int id)
{
	int i;
	for ( i = 0; i < l->length; i++)
	{
		if (l->data[i].id==id)
		{
			return i;
		}
	}
	return -1;
}
int deletebyid(struct idlist* l, int id)
{
	int idx;
	int j;
	idx = findbyid(l, id);
		if (idx==-1)
		{
			return 0;
		}
	for ( j = idx+1; j < l->length; j++)
	{
		l->data[j - 1] = l->data[j];

	}
	l->length--;
	return 1;
}
int main()
{
	struct idlist l;
	int i;
	l.length = 4;
	l.data[0].id = 1001;
	l.data[1].id = 1002;
	l.data[2].id = 1003;
	l.data[3].id = 1004;
	printf("É¾³ıÇ°£º");
	for ( i = 0; i < l.length; i++)
	{
		printf("%d ", l.data[i].id);
	}
	printf("\n");
	deletebyid(&l, 1002);
	printf("É¾³ıºó:");
	for ( i = 0; i < l.length; i++)
	{
		printf("%d ", l.data[i].id);
	}
	printf("\n");
	return 0;
}