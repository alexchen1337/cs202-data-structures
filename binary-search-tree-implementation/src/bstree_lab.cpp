// Alex Chen
// bstree_lab.cpp
// 4/16/2024

#include <vector>
#include <string>
#include <iostream>
#include <cstdio>
#include "../include/bstree.hpp"
using namespace std;
using CS140::BSTree;
using CS140::BSTNode;

int BSTree::Depth(const string &key) const
{
  BSTNode *n;
  int depth = 0;

  n = sentinel->right;
  while(true){
    if (n == sentinel) return -1;
    if (key == n->key) return depth;
    n = (key < n->key) ? n->left : n->right;
    depth++;
  }
  (void) key;
  return -1;
}
           
int BSTree::Height() const
{
  return recursive_find_height(sentinel->right);
}

vector <string> BSTree::Ordered_Keys() const
{
  BSTNode *n;
  vector<string> rv;
  n = sentinel->right;
  make_key_vector(n, rv);
  return rv;
}
    
BSTree::BSTree(const BSTree &t)        
{
  sentinel = new BSTNode;
    sentinel->left = sentinel->right = sentinel->parent = sentinel;
    sentinel->key = "---SENTINEL---";
    sentinel->val = NULL;
    size = 0;

    // if the original tree is not empty, create a balanced copy
    if (!t.Empty()) {
        vector<string> keys = t.Ordered_Keys();
        vector<void *> values = t.Ordered_Vals();
        sentinel->right = make_balanced_tree(keys, values, 0, keys.size());
        size = keys.size();  // Set the size to the number of nodes
    }
}

BSTree& BSTree::operator= (const BSTree &t) 
{
  if (this != &t) {
    Clear(); // clear the current tree

    // get ordered keys and values
    vector<string> keys = t.Ordered_Keys();
    vector<void *> values = t.Ordered_Vals();

    // make the tree balanced using sorted keys and values
    sentinel->right = make_balanced_tree(keys, values, 0, keys.size());

    size = keys.size();  // update the size of the tree
  }
  return *this;
}

int BSTree::recursive_find_height(const BSTNode *n) const
{
  if (n == sentinel) return 0; // no nodes, height = 0
  int l = recursive_find_height(n->left); // recursive calls for left and right
  int r = recursive_find_height(n->right);
  return max(l, r) + 1; // height of the current node is 1 plus the max of the heights of the left and right subtrees.
}

void BSTree::make_key_vector(const BSTNode *n, vector<string> &v) const
{
  if (n == sentinel) return;
  make_key_vector(n->left, v);
  v.push_back(n->key);
  make_key_vector(n->right, v);
}

BSTNode *BSTree::make_balanced_tree(const vector<string> &sorted_keys, 
const vector<void *> &vals,
size_t first_index,
size_t num_indices) const
{
  if (num_indices == 0) return sentinel;  // base case: no elements to include in the subtree
    int middle = first_index + (num_indices / 2);  // Find the middle index
    BSTNode *node = new BSTNode;
    node->key = sorted_keys[middle];
    node->val = vals[middle];
    node->left = make_balanced_tree(sorted_keys, vals, first_index, middle - first_index);
    node->right = make_balanced_tree(sorted_keys, vals, middle + 1, num_indices - (middle - first_index) - 1);

    // Set parent pointers for the children, if they are not the sentinel
    if (node->left != sentinel) {
        node->left->parent = node;
    }
    if (node->right != sentinel) {
        node->right->parent = node;
    }

    return node;  // return the new node
}
