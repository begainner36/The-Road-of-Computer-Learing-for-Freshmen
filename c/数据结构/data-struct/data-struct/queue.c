//#include<stdio.h>
//int rear=-1, front=-1;
//int A[10];
//int is_empty()
//{
//	if (rear == -1 && front == -1)
//		return 1;
//	else return 0;
//}
//void enqueue(int x)
//{
//	if (is_empty())
//	{
//		front = 0;
//		rear = 0;
//		A[0] = x;
//		return;
//	}
//	else if ((rear + 1) % 10 == front)
//	{
//		printf("the queue is full");
//		return;
//	}
//	else
//	{
//		rear = (rear + 1) % 10;
//		A[rear] = x;
//	}
//}
//void dequeue()
//{
//	if (is_empty())
//	{
//		front = 0; rear = 0;
//		return;
//	}
//	else if (front == rear)
//	{
//		printf("the queue has only one element");
//		front = -1; rear = -1;
//		return;
//	}
//	else
//	{
//		front = (front + 1) % 10;
//		return;
//	}
//}
//int elfront()
//{
//	return A[front];
//}
//int main()
//{
//	enqueue(1);
//	enqueue(10);
//	enqueue(12);
//	enqueue(3);
//	enqueue(4);
//	enqueue(5);
//	enqueue(2);
//	dequeue();
//	dequeue();
//	dequeue();
//	enqueue(5);
//	enqueue(2);
//	enqueue(52);
//	enqueue(7);
//	enqueue(19);
//	for (int i = front; i != rear+1; i = (i + 1) % 10)
//		printf("%d ", A[i]);
//
//
//}