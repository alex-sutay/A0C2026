#include <stdbool.h>
#include <math.h>

#include "utils.h"


typedef struct {
    int neighbor_ct;
    int neighbor_ids[4];  // notably, these will be IDs, which is idx+1, so 0 means not filled
} node_t;

// I saw 4 digit nodes in the list, but no 5 digit nodes
#define MAX_NODES 10000

node_t g_nodes[MAX_NODES] = { 0 };
bool g_dirty_nodes = false;

// odds are we'll need to reuse this for part 2
int parse_input(char* input, bool debug) {
    int ret = FAILURE;
    int this_id = 0;
    int conn_id = 0;
    bool more_connections = true;
    bool cont = true;

    while (cont) {
        // find the first number in the line
        this_id = atoi(input);

        // skip past the number
        input += ((int)log10(this_id)) + 1;
        if (*input != '-') {
            THROW("got unexpected next character '%c'", *input);
        }

        // get the connection
        more_connections = true;
        while (more_connections) {
            conn_id = atoi(input + 1);

            // connect them
            if (g_nodes[this_id-1].neighbor_ct == 4 || g_nodes[conn_id-1].neighbor_ct == 4) {
                THROW("Overloaded a node");
            }
            PRINT("connecting id: %d conn_id: %d\n", this_id, conn_id);
            g_nodes[this_id-1].neighbor_ids[g_nodes[this_id-1].neighbor_ct] = conn_id;
            g_nodes[this_id-1].neighbor_ct++;
            g_nodes[conn_id-1].neighbor_ids[g_nodes[conn_id-1].neighbor_ct] = this_id;
            g_nodes[conn_id-1].neighbor_ct++;

            // skip past the number
            input += ((int)log10(conn_id)) + 2;
            switch (*input) {
                case ',':
                    // there's another connection
                    break;
                case '\n':
                    // end of the line, move to next one
                    input++;
                    more_connections = false;
                    break;
                case '\0':
                    // end of the input
                    more_connections = false;
                    cont = false;
                    break;
                default:
                    THROW("Unexpected next character: %c", *input);
            }
        }
    }

    g_dirty_nodes = true;
    ret = SUCCESS;
cleanup:
    return ret;
}


int day6(char* input, int* ret_ptr, bool debug) {
    int ret = FAILURE;
    int this_node_idx = 0;
    int next_node_idx = 0;
    int this_neighbor = 0;
    int neighbors_continue_id[2] = { 0 };
    int neighbors_previous_id[2] = { 0 };
    int diagonal_walk[100] = { 0 };
    int diagonal_ct = 0;

    // parse the input
    if (!g_dirty_nodes) {
        TRY(parse_input(input, debug));
    }

    // find a corner - should be a node with only 2 connections
    for (int i = 0; i < MAX_NODES; i++) {
        if (g_nodes[i].neighbor_ct == 2) {
            this_node_idx = i;
            PRINT("Found a corner: id %d\n", this_node_idx + 1)
            break;
        }
    }

    // walk diagonally
    do {
        PRINT("Continuing the walk from diagonal id %d\n", this_node_idx + 1);
        diagonal_walk[diagonal_ct++] = this_node_idx + 1;
        // follow the two connections
        this_neighbor = 0;
        for (int i = 0; i < 4; i++) {
            if (g_nodes[this_node_idx].neighbor_ids[i] != 0 
                    && g_nodes[this_node_idx].neighbor_ids[i] != neighbors_previous_id[0] 
                    && g_nodes[this_node_idx].neighbor_ids[i] != neighbors_previous_id[1]) {
                PRINT("Valid next neighbor %d\n", g_nodes[this_node_idx].neighbor_ids[i])
                if (this_neighbor == 2) {
                    THROW("found too many valid next neighbors");
                }
                neighbors_continue_id[this_neighbor++] = g_nodes[this_node_idx].neighbor_ids[i];
            }
        }

        // find the connection they have in common
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (g_nodes[neighbors_continue_id[0] - 1].neighbor_ids[i] == g_nodes[neighbors_continue_id[1] - 1].neighbor_ids[j]
                        && g_nodes[neighbors_continue_id[0] - 1].neighbor_ids[i] != 0  // while we're near an edge
                        && g_nodes[neighbors_continue_id[0] - 1].neighbor_ids[i] - 1 != this_node_idx) {  // don't go backwards
                    PRINT("Both neighbors (%d and %d) have common neighbor %d\n", neighbors_continue_id[0], neighbors_continue_id[1], g_nodes[neighbors_continue_id[0] - 1].neighbor_ids[i]);
                    next_node_idx = g_nodes[neighbors_continue_id[0] - 1].neighbor_ids[i] - 1;
                }
            }
        }
        this_node_idx = next_node_idx;

        neighbors_previous_id[0] = neighbors_continue_id[0];
        neighbors_previous_id[1] = neighbors_continue_id[1];
        // once the diagonal we walked to only has 2 neighbors, we're at the other corner
    } while (g_nodes[this_node_idx].neighbor_ct != 2);
    // add the one we exited on
    diagonal_walk[diagonal_ct++] = this_node_idx + 1;
    
    // find the center of the grid, the midpoint of the array of diagonals
    PRINT("Diagonal values: %d", diagonal_walk[0]);
    for (int i = 1; i < diagonal_ct; i++) {
        PRINT(" - %d", diagonal_walk[i]);
    }
    PRINT("\n");
    *ret_ptr = diagonal_walk[diagonal_ct >> 1];
    ret = SUCCESS;
cleanup:
    return ret;
}

int day6_part2(char* input, int* ret_ptr, bool debug) {
    int ret = FAILURE;
    *ret_ptr = -1;
    PRINT("NOT YET IMPLEMENTED");
    return ret;
}