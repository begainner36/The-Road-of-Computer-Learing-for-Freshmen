//#include<stdio.h>
//#include<stdlib.h>
//struct Node
//{
//	int data;
//	struct Node* link;
//};
//struct Node* front = NULL;struct Node* rear = NULL;
//void enqueue(int x)
//{
//	struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
//	temp->data = x;
//	temp->link = NULL;
//	if (front == NULL && rear == NULL)
//	{
//		front = rear = temp;return;
//	}
//	rear->link = temp;
//	rear = temp;
//}
//void dequeue()
//{
//	struct Node* temp = front;
//	if (front == NULL && rear == NULL)
//	{
//		printf("the queue is empty");return -1;
//	}
//	if (front == rear)
//	{
//		front = rear = NULL;return;
//	}
//	front = front->link;
//	temp->link = NULL;
//	free(temp);
//}
//void queueprint()
//{ 
//	struct Node* temp = front;
//	while (temp != NULL)
//	{
//		printf("%d ", temp->data);
//		temp = temp->link;
//	}
//}
//int main()
//{
//	enqueue(9);
//	enqueue(2);
//	enqueue(3);
//	enqueue(6);
//	enqueue(123);
//	enqueue(21);
//	dequeue();
//	dequeue();
//	dequeue();
//	enqueue(1123);
//	enqueue(122);
//	enqueue(1543);
//	enqueue(127);
//	queueprint();
//
//
//
//}
