//#include<stdio.h>
//#include<stdlib.h>
//struct BstNode {
//	int data;
//	struct BstNode* left;
//	struct BstNode* right;
//};
//struct BstNode* root=NULL;
//void insert(struct BstNode* root, int x)
//{
//	struct BstNode* temp = (struct BstNode*)malloc(sizeof(struct BstNode));
//	temp->data = x;
//	temp->left = NULL;
//	temp->right = NULL;
//	if (root == NULL)
//	{
//		root = temp;return;
//	}
//	struct BstNode* temp1 = root;
//	struct BstNode* temp2;
//	int choose=0;
//	while (temp1 != NULL)
//	{
//		choose = (temp->data <= temp1->data) ? 1 : 2;
//		switch (choose)
//		{
//		case '1':temp1 = temp1->left;break;
//		case '2':temp1 = temp1->right;break;
//		}
//		if (temp1 != NULL)
//			temp2 = temp1;
//	}
//	switch (choose)
//	{
//	case'1':temp2->left = temp;
//	case'2':temp2->right = temp;
//	}
//
//}