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
	if (root ==NULL)
		root = creatnode(x);
	else if (x <= root->data)
		root->left = insert(root->left, x);
	else
		root->right = insert(root->right, x);
	return root;
}
void Preorder(struct BstNode* root)
{
	if (root == NULL)
		return;
	Preorder(root->left);
	printf("%d ", root->data);

	Preorder(root->right);
}
void Inorder(struct BstNode* root)
{
	if (root == NULL)
		return;
	printf("%d ", root->data);
	Inorder(root->left);
	Inorder(root->right);
}
void Postorder(struct BstNode* root)
{
	if (root == NULL)
		return;
	Postorder(root->left);
	Postorder(root->right);
	printf("%d ", root->data);
}
int main()
{
	root = insert(root, 6);
	root = insert(root, 2);
	root = insert(root, 23);
	root = insert(root, 4);
	root = insert(root, 5);
	root = insert(root, 1);
	root = insert(root, 43);
	root = insert(root, 5);
	root = insert(root,12);
	Preorder(root);
	printf("\n");
	Inorder(root);
	printf("\n");
	Postorder(root);
	printf("\n");
}