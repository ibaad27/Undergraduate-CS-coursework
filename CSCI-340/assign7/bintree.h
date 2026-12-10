/******************************************************************************************

Syed Mohammed Ibaad Ul haq

Section 2

implementation of various functions related to binary trees, including tree traversals
 (preorder, inorder, postorder, levelorder), manipulation of tree nodes, and tree deletion.
********************************************************************************************/

#ifndef NIU_CSCI330_BINTREE_IMPL_H
#define NIU_CSCI330_BINTREE_IMPL_H

#include "bintree.decl.h"
#include <queue>

#include <vector>
#include <cstddef>


using namespace std;

//preorder traversal of the binary tree
template <typename BINTREENODE, typename FN>
void preorder(BINTREENODE* root, FN fn) {
	if (root != nullptr)
	{
		fn(root);
		preorder(root->left, fn);
		preorder(root->right, fn);
	}
	


}
//inorder traversal of the binary tree
template <typename BINTREENODE, typename FN>
void inorder(BINTREENODE* root, FN fn) {
	if (root != nullptr) 
	{
		inorder(root->left, fn);
		fn(root);
		inorder(root->right, fn);
	}
}
//postorder traversal of the binary tree
template <typename BINTREENODE, typename FN>
void postorder(BINTREENODE* root, FN fn) {
	if (root != nullptr)
	{
		postorder(root->left, fn);
		postorder(root->right, fn);
		fn(root);
	}

}
//level-order traversal of the binary tree
template <typename BINTREENODE, typename FN>
void levelorder(BINTREENODE* root, FN fn) {
	
		queue < BINTREENODE* > TEMPQUEUE;

	TEMPQUEUE.push(root);

	
	
	while (!TEMPQUEUE.empty())
	{
		BINTREENODE* node = TEMPQUEUE.front();
		fn(node);
		TEMPQUEUE.pop();
		if (node->left != nullptr)
			TEMPQUEUE.push(node->left);
		if (node->right != nullptr)
			TEMPQUEUE.push(node->right);

	}
	
	
}

//get the children of a node in the tilted binary tree
template <typename BINTREENODE>
std::vector <BINTREENODE*> tilted_get_children(BINTREENODE* node) {

	vector <BINTREENODE*> TEMP;

	if (node->left != nullptr)
	{
	TEMP.push_back(node->left);
			node = node->left;

		while (node->right != nullptr)
		{
			TEMP.push_back(node->right);
			node = node->right;
		}
	}
	return TEMP;

}

//find the parent of a node in the tilted binary tree
template <typename BINTREENODE>
void get_level_helper(BINTREENODE& root) {
	if (root == nullptr)
	{
		
		return;
	}
	if  (root->left != nullptr)
	{
	root->left->parent = root;
		
		
		
	}
	if (root->right != nullptr)
	{
		
	root->right->parent = root;
		
	}
		get_level_helper(root->left);
	get_level_helper(root->right);
	
	
}
 //find the parent of a node in the tilted binary tree
template <typename BINTREENODE>
BINTREENODE* tilted_find_parent(BINTREENODE* node) {
	
	get_level_helper(node);
		return node->parent; 
}
//perform a level-order traversal of the tilted binary tree
template <typename BINTREENODE, typename FN>
void tilted_levelorder(BINTREENODE* root, FN fn) {
	if (root == nullptr)
	{
		return;
	}
	fn(root);
	tilted_levelorder(root->right, fn);
	tilted_levelorder(root->left, fn);
}
//delete all nodes in the binary tree
template <typename BINTREENODE>
void delete_tree(BINTREENODE*& node) {
	if (node == NULL) return;

	
	delete_tree(node->left);
	delete_tree(node->right);

	
		delete node;
}

#endif
