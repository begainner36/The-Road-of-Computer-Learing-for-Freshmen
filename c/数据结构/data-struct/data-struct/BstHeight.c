#include<stdio.h>
#include<stdlib.h>
#include<time.h>
struct BstNode {
	int data;
	struct BstNode* left;
	struct BstNode* right;
};
struct BstNode* root = NULL;
struct BstNode* creatNode(int data)
{
	struct BstNode* temp = (struct BstNode*)malloc(sizeof(struct BstNode));
	temp->data = data;
	temp->left = NULL;
	temp->right = NULL;
}
struct BstNode* insert(struct BstNode* root, int x)
{
	if (root == NULL)
		root = creatNode(x);
	else if (x <= root->data)
		root->left = insert(root->left, x);
	else
		root->right = insert(root->right, x);
	return root;
}
int Height(struct BstNode* root)
{
	if (root == NULL)
		return -1;
	int leftheight = Height(root->left);
	int rightheight = Height(root->right);
	return (leftheight >= rightheight ? leftheight : rightheight) + 1;

}
int main()
{
	root = insert(root, 12);
	root = insert(root,4);
	root = insert(root, 8);
	root = insert(root, 2);
	root = insert(root, 13);
	root = insert(root, 19);
	root = insert(root, 9);
	printf("%d", Height(root));
}