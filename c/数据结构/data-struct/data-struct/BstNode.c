//#include<stdio.h>
//#include<stdlib.h>
//#include<time.h>
//struct BstNode {
//	int data;
//	struct BstNode* left;
//	struct BstNode* right;
//};
//struct BstNode* root=NULL;
//struct BstNode* creatNode(int data)
//{
//	struct BstNode* temp = (struct BstNode*)malloc(sizeof(struct BstNode));
//	temp->data = data;
//	temp->left = NULL;
//	temp->right = NULL;
//}
//struct BstNode* insert(struct BstNode* root, int x)
//{
//	if (root == NULL)
//		root = creatNode(x);
//	else if (x <= root->data)
//		root->left = insert(root->left, x);
//	else
//		root->right = insert(root->right, x);
//	return root;
//}
// int search(struct BstNode* root, int data)
//{
//	if (root == NULL)return -1;
//	else if (data < root->data)
//		return search(root->left, data);
//	else if (data > root->data)
//		return search(root->right, data);
//	else
//		return 1;
//}
// int main()
// {
//	root= insert(root, 10);
//	 insert(root, 13);
//	 insert(root, 14);
//	 insert(root, 18);
//	 insert(root, 18);
//	 int x = search(root, 18);
//	 printf("%d ", x);
// }
