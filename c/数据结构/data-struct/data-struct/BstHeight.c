//#include<stdio.h>
//#include<stdlib.h>
//#include<time.h>
//struct bstnode {
//	int data;
//	struct bstnode* left;
//	struct bstnode* right;
//};
//struct bstnode* root = null;
//struct bstnode* creatnode(int data)
//{
//	struct bstnode* temp = (struct bstnode*)malloc(sizeof(struct bstnode));
//	temp->data = data;
//	temp->left = null;
//	temp->right = null;
//}
//struct bstnode* insert(struct bstnode* root, int x)
//{
//	if (root == null)
//		root = creatnode(x);
//	else if (x <= root->data)
//		root->left = insert(root->left, x);
//	else
//		root->right = insert(root->right, x);
//	return root;
//}
//int height(struct bstnode* root)
//{
//	if (root == null)
//		return -1;
//	int leftheight = height(root->left);
//	int rightheight = height(root->right);
//	return (leftheight >= rightheight ? leftheight : rightheight) + 1;
//
//}
//int main()
//{
//	root = insert(root, 12);
//	root = insert(root,4);
//	root = insert(root, 8);
//	root = insert(root, 2);
//	root = insert(root, 13);
//	root = insert(root, 19);
//	root = insert(root, 9);
//	printf("%d", height(root));
//}