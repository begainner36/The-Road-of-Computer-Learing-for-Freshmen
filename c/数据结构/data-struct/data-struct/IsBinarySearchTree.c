#include<stdio.h>
#include<stdlib.h>
struct BstNode {
	int data;
	struct BstNode* left;
	struct BstNode* right;
};
struct BstNode* root = NULL;
struct BstNode* creatnode(int data)
{
	struct BstNode* temp = (struct BstNode*)malloc(sizeof(struct BstNode));
	temp->data = data;
	temp->left = NULL;
	temp->right = NULL;
}
struct BstNode* insert(struct BstNode* root, int x)
{
	if (root == NULL)
		root = creatnode(x);
	else if (x <= root->data)
		root->left = insert(root->left, x);
	else
		root->right = insert(root->right, x);
	return root;
}
int IsSubtreelesser(struct BstNode* root, int data)
{
	if (root == NULL)return 1;
	if (root->data < data
		&& IsSubtreelesser(root->left, data) && IsSubtreelesser(root->right, data))
		return 1;
	else return 0;
}
int IsSubtreeGreater(struct BstNode* root, int data)
{
	if (root == NULL)return 1;
	if (root->data > data
		&& IsSubtreeGreater(root->left, data) && IsSubtreeGreater(root->right, data))
		return 1;
	else return 0;
}
int IsBinarySearchtree(struct BstNode* root)
{
	if (root == NULL)return 1;
	if (IsSubtreelesser(root->left, root->data) && IsSubtreeGreater(root->right, root->data)
		&& IsBinarySearchtree(root->left) && IsBinarySearchtree(root->right))
		return 1;
	else return 0;
}
int main()
{
	root = insert(root, 9);
	root = insert(root, 7);
	root = insert(root, 5);
	root = insert(root, 6);
	root = insert(root, 4);
	root = insert(root, 3);
	root = insert(root, 12);
	root = insert(root, 10);
	root = insert(root, 13);
	root = insert(root, 15);
	root = insert(root, 14);
	printf("%d", IsBinarySearchtree(root));
}