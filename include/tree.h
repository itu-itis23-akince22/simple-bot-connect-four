#ifndef TREE_H
#define TREE_H

#include "connect4.h"

// A node for generic tree
typedef struct TreeNode
{
    int num_children;           // Number of children (-1 if it is not yet known, 0 if it is a terminal node i.e. board is full)
    GameState *game_state;
    struct TreeNode **children; // Array of child nodes
} TreeNode;

// Given a game state, return a tree node
TreeNode *init_node(GameState *gs);

// Given a game state, construct the tree up to the given depth using the available moves for each node
// Returns the root node
// You can assume that depth >= 2
TreeNode *init_tree(GameState *gs, int depth);
void init_tree_recursive(TreeNode* node, int depth); // my helper function

// Frees the tree
void free_tree(TreeNode *root);
void free_tree_recursive(TreeNode* node); // my helper function

// Expand all leaf nodes of the tree by one level
void expand_tree(TreeNode *root);
void expand_tree_recursive(TreeNode* node); // my helper function

// Count the number of nodes in the tree 
int node_count(TreeNode *root);
void node_count_recursive(TreeNode* node, int* count); // my helper function 

// Print the tree for debugging purposes (optional)
void print_tree(TreeNode *root, int level);

#endif