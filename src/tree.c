/**
 * Tree implementation functions
 */

#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// ---------------- Helper utilities ----------------
static void allocate_and_generate_children(TreeNode *node);

// ---------------- API Implementations ----------------

// Given a game state, return a tree node
TreeNode *init_node(GameState *gs)
{
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    if (!node)
        return NULL;
    node->num_children = -1; // not expanded yet
    node->game_state = gs;   // take ownership of gs pointer
    node->children = NULL;
    return node;
}

// Recursively build the tree up to depth
void init_tree_recursive(TreeNode *node, int depth)
{
    if (depth <= 1)
        return; // stop – do not expand further

    // Do not expand finished game states
    GameStatus status = get_game_status(node->game_state);
    if (status != IN_PROGRESS)
    {
        // Leave as unexpanded (-1) so tests expecting -1 for finished games pass
        return;
    }

    // Expand this node (one level)
    allocate_and_generate_children(node);
    if (node->num_children <= 0)
        return; // no moves or allocation issue

    // Recurse for children
    for (int i = 0; i < node->num_children; i++)
    {
        init_tree_recursive(node->children[i], depth - 1);
    }
}

// Given a game state, construct the tree up to the given depth
TreeNode *init_tree(GameState *gs, int depth)
{
    if (depth < 1)
        depth = 1;
    TreeNode *root = init_node(gs);
    if (depth >= 2)
        init_tree_recursive(root, depth);
    return root;
}

// Frees recursively
void free_tree_recursive(TreeNode *node)
{
    if (!node)
        return;
    if (node->num_children >= 0 && node->children)
    {
        for (int i = 0; i < node->num_children; i++)
        {
            free_tree_recursive(node->children[i]);
        }
        free(node->children);
        node->children = NULL;
    }
    // Free owned game state
    if (node->game_state)
    {
        free_game_state(node->game_state);
        node->game_state = NULL;
    }
    free(node);
}

void free_tree(TreeNode *root)
{
    free_tree_recursive(root);
}

// Expand all leaf nodes (nodes with num_children == -1) by one level
void expand_tree_recursive(TreeNode *node)
{
    if (!node)
        return;
    if (node->num_children == -1)
    {
        // If game finished, do not expand
        if (get_game_status(node->game_state) != IN_PROGRESS)
            return;                           // Keep as -1 per tests
        allocate_and_generate_children(node); // only one level (children stay unexpanded)
        return;
    }
    if (node->num_children > 0 && node->children)
    {
        for (int i = 0; i < node->num_children; i++)
            expand_tree_recursive(node->children[i]);
    }
}

void expand_tree(TreeNode *root)
{
    expand_tree_recursive(root);
}

// Count nodes
void node_count_recursive(TreeNode *node, int *count)
{
    if (!node)
        return;
    (*count)++;
    if (node->num_children >= 0 && node->children)
    {
        for (int i = 0; i < node->num_children; i++)
            node_count_recursive(node->children[i], count);
    }
}

int node_count(TreeNode *root)
{
    int count = 0;
    node_count_recursive(root, &count);
    return count;
}

// Simple printer (optional)
void print_tree(TreeNode *root, int level)
{
    if (!root)
        return;
    for (int i = 0; i < level; i++)
        printf("  ");
    printf("Level %d | children: %d | next_turn: %c | eval: %d\n", level, root->num_children, root->game_state->next_turn ? 'O' : 'X', root->game_state->evaluation);
    if (root->num_children >= 0 && root->children)
    {
        for (int i = 0; i < root->num_children; i++)
            print_tree(root->children[i], level + 1);
    }
}

// ---------------- Internal Helper ----------------

static void allocate_and_generate_children(TreeNode *node)
{
    GameState *gs = node->game_state;
    int width = gs->width;
    bool *moves = (bool *)malloc(width * sizeof(bool));
    if (!moves)
        return;
    memset(moves, 0, width * sizeof(bool));
    int move_count = available_moves(gs, moves);

    // If there are no moves (draw / full board) set children accordingly
    if (move_count == 0)
    {
        node->num_children = 0; // terminal full board
        node->children = NULL;
        free(moves);
        return;
    }

    node->num_children = move_count;
    node->children = (TreeNode **)malloc(move_count * sizeof(TreeNode *));
    if (!node->children)
    {
        node->num_children = -1; // rollback
        free(moves);
        return;
    }

    int idx = 0;
    for (int c = 0; c < width; c++)
    {
        if (moves[c])
        {
            GameState *child_gs = make_move(gs, c);
            node->children[idx++] = init_node(child_gs);
        }
    }
    free(moves);
}
