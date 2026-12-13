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
//struct bstnode* findmin(struct bstnode* root)
//{
//	while (root->left != null)
//		root = root->left;
//	return root;
//}
//struct bstnode* findmax(struct bstnode* root)
//{
//	while (root->right != null)
//		root = root->right;
//	return root;
//}
//struct bstnode* findmin(struct bstnode* root)
//{
//	if (root->left == null)
//		return root;
//	root = findmin(root->left);
//	return root;
//}
//struct bstnode* findmax(struct bstnode* root)
//{
//	if (root->right == null)
//		return root;
//	root = findmax(root->right);
//	return root;
//}
//int main()
//{
//	root = insert(root, 14);
//	root = insert(root, 17);
//	root = insert(root, 23);
//	root = insert(root, 354);
//	root = insert(root, 1);
//	root = insert(root, 4);
//	struct bstnode* min = findmin(root);
//	struct bstnode* max = findmax(root);
//	struct bstnode* min = findmin(root);
//	struct bstnode* max = findmax(root);
//	printf("%d %d", min->data, max->data);
//	//printf("%d %d", min->data, max->data);
//
//
//
//}
//
