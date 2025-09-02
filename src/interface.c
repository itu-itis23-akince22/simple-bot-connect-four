// ONLY MODIFY THE "apply_move_to_tree" FUNCTION

#include "interface.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

// - Update the root according to "move"
// - Prune unnecessary subtrees
// - Expand the tree one more depth
// - if node count is less than game_width^(depth-2), then expand the tree one more depth
void apply_move_to_tree(TreeNode **root, int move, int initial_tree_depth)
{
    if (!root || !*root)
        return;

    TreeNode *old_root = *root;

    // If root not expanded or invalid move index, nothing to do
    if (old_root->num_children <= 0 || move < 0 || move >= old_root->num_children)
        return;

    // New root is the selected child
    TreeNode *new_root = old_root->children[move];

    // Detach chosen child from siblings to avoid double-free
    // First null out its pointer in array (not strictly needed) then free whole old root except new_root subtree
    old_root->children[move] = NULL;

    // Free the rest of the tree (old root and remaining children)
    // Temporarily set new_root->num_children to itself unaffected
    for (int i = 0; i < old_root->num_children; i++)
    {
        if (old_root->children[i])
            free_tree(old_root->children[i]);
    }
    // Free container arrays and game state of old root
    if (old_root->children)
        free(old_root->children);
    if (old_root->game_state)
        free_game_state(old_root->game_state);
    free(old_root);

    *root = new_root; // update caller's root pointer

    // Ensure new root has its num_children consistent (it was previously a child so num_children should be -1)
    // Expand by one level
    expand_tree(*root);

    // If node_count less than width^(initial_tree_depth-2) then expand one more level
    int threshold_power = initial_tree_depth - 2;
    if (threshold_power < 0)
        threshold_power = 0;
    int threshold = 1;
    for (int i = 0; i < threshold_power; i++)
        threshold *= (*root)->game_state->width;

    if (node_count(*root) < threshold)
    {
        expand_tree(*root);
    }
}

int get_random_move(GameState *gs)
{
    // This function assumes that there is at least one available move
    bool moves[gs->width];
    memset(moves, false, gs->width * sizeof(bool));
    int move_count = available_moves(gs, moves);

    return rand() % move_count;
}

int get_human_move(GameState *gs)
{
    bool moves[gs->width];
    memset(moves, 0, gs->width * sizeof(bool));
    available_moves(gs, moves);

    printf("Available moves: ");
    for (int i = 0; i < gs->width; i++)
    {
        if (moves[i])
            printf("%d ", i);
    }

    char c;
    printf("\nEnter your move: ");
    c = getchar();
    getchar(); // dump newline character
    int human_move = c - '0';

    // get the index of the move among the children, not the all moves
    int move_among_children = 0;

    for (int i = 0; i <= human_move; i++)
    {
        if (moves[i])
        {
            move_among_children++;
        }
    }

    return move_among_children - 1;
}

void play_game(int game_width, int game_height, int tree_depth, bool play_against_human)
{
    // Init game state
    GameState *state = init_game_state(game_width, game_height);

    // Init tree
    TreeNode *root = init_tree(state, tree_depth);

    int move;

    // While game is not over
    while (get_game_status(root->game_state) == IN_PROGRESS)
    {
        // Get the move
        if (root->game_state->next_turn) // Player 2
        {
            if (play_against_human)
                move = get_human_move(root->game_state);
            else
                move = get_random_move(root->game_state);
        }
        else // Player 1
        {
            move = best_move(root);
        }

        // Apply the move
        apply_move_to_tree(&root, move, tree_depth);

        // Print the board
        printf("Node Count: %d\n", node_count(root));
        print_game_state(root->game_state);
    }

    // Declare the winner
    if (get_game_status(root->game_state) == DRAW)
        printf("It is a draw\n");
    else
        printf("Player %d won!\n", get_game_status(root->game_state) + 1);

    free_tree(root);
}
