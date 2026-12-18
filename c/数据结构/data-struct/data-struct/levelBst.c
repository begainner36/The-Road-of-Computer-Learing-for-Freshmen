//#include<stdio.h>
//#include<stdlib.h>
//#include<time.h>
//
//#define MAX 1024                 /* 不要用 max：stdlib.h 里已经定义了 max */
//
//struct bstnode {
//	int data;
//	struct bstnode* left;
//	struct bstnode* right;
//};
//
//struct bstnode* root = NULL;
//struct bstnode* arr[MAX];
//
///* 队列：区间 [front, rear) */
//int front = 0;
//int rear = 0;
//
//struct bstnode* creatnode(int data)
//{
//	struct bstnode* temp = (struct bstnode*)malloc(sizeof(struct bstnode));
//	if (temp == NULL)
//		return NULL;
//	temp->data = data;
//	temp->left = NULL;
//	temp->right = NULL;
//	return temp;                 /* 关键：必须有返回值 */
//}
//
//struct bstnode* insert(struct bstnode* node, int x)
//{
//	if (node == NULL)
//		return creatnode(x);
//	if (x <= node->data)
//		node->left = insert(node->left, x);
//	else
//		node->right = insert(node->right, x);
//	return node;
//}
//
//int is_empty(void)
//{
//	return front == rear;        /* 队列空 = 头尾重合 */
//}
//
//void enqueue(struct bstnode* node)
//{
//	if (node == NULL)
//		return;
//	if (rear >= MAX)
//		return;                  /* 简单防溢出 */
//	arr[rear++] = node;
//}
//
//struct bstnode* dequeue(void)
//{
//	if (is_empty())
//		return NULL;
//	return arr[front++];
//}
//
//void levelbst(struct bstnode* start)
//{
//	front = rear = 0;            /* 每次遍历前清空队列 */
//	if (start == NULL)
//		return;
//
//	enqueue(start);
//	while (!is_empty())
//	{
//		struct bstnode* cur = dequeue();
//		printf("%d ", cur->data);   /* 用刚出队的节点，不是 arr[front] */
//		enqueue(cur->left);
//		enqueue(cur->right);
//	}
//	printf("\n");
//}
//
//int main(void)
//{
//	root = insert(root, 9);
//	root = insert(root, 6);
//	root = insert(root, 7);
//	root = insert(root, 19);
//	root = insert(root, 22);
//	root = insert(root, 13);
//	root = insert(root, 4);
//	root = insert(root, 8);
//	root = insert(root, 12);
//	root = insert(root, 21);
//
//	levelbst(root);
//	return 0;
//}
