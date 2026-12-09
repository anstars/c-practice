#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<string.h>
#define MAX 100
struct student
struct score
{
	struct student data[MAX];
	int length;
};
int findbyname(struct score* L, const char* name)
{
	int i;
	for ( i = 0; i <L->length ; i++)
	{
		if (strcmp(L->data[i].name,name)==0)
		{
			return i;
		}
	}
	return -1;
}
int main()
{
	struct score L;
	struct student s1 = { "张三" };
	struct student s2 = { "李四" };
	L.length = 2;
	L.data[0] = s1;
	L.data[1] = s2;
	printf("%d\n", findbyname(&L, "李四"));
	printf("%d\n", findbyname(&L, "王五"));
	return 0;
}