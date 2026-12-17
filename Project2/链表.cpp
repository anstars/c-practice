#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<string.h>
#include<stdlib.h>
struct node
{
	int data;
	struct node* next;
};
struct node* createnode(int data)
{
	struct node* p = (struct node*)malloc(sizeof(struct node));
	if (p==NULL)
	{
		return NULL;
	}
	p->data = data;
	p->next = NULL;
	return p;
}
void printlist(struct node* head)
{
	struct node* p = head;
	while (p != NULL)
	{
		printf("%d", p->data);
		p = p->next;
	}
	printf("\n");
}
void freelist(struct node* head)
{
	struct node* p = head;
	while (p != NULL)
	{
		struct node* next = p->next;
		free(p);
		p = next;
	}
}
int main()
{
	struct node* a = createnode(1001);
	struct node* b = createnode(1002);
	struct node* c = createnode(1003);
	a->next = b;
	b->next = c;
	printlist(a);
	freelist(a);
	return 0;
}