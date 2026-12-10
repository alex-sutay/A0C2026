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


int day6(char* input, char** ret_ptr, bool debug) {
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
    TRY(int_to_string(diagonal_walk[diagonal_ct >> 1], ret_ptr));
    ret = SUCCESS;
cleanup:
    return ret;
}

/*
int disconnect_node(int idx1) {
    int found = 0;

    for (int i = 0; i < 4; i++) {
        if (g_nodes[idx1].neighbor_ids[i] == idx2 + 1) {
            g_nodes[idx1].neighbor_ids[i] = 0;
            g_nodes[idx1].neighbor_ct -= 1;
            found++;
        }
        if (g_nodes[idx2].neighbor_ids[i] == idx1 + 1) {
            g_nodes[idx2].neighbor_ids[i] = 0;
            g_nodes[idx2].neighbor_ct -= 1;
            found++;
        }
    }

    if (found != 2) {
        return FAILURE;
    } else {
        return SUCCESS;
    }
}

bool has_neighbor(int idx1, int idx2) {
    for (int i = 0; i < 4; i++) {
        if (g_nodes[idx1].neighbor_ids[i] == idx2 + 1) {
            return true;
        }
    }
    return false;
} */

int day6_part2(char* input, char** ret_ptr, bool debug) {
    int ret = FAILURE;
    /*
    Idea: Start with a corner, and pick a direction to go. This will be the top row of our grid
    Track the next row down as well. That's how you know which way is forward, and don't accidentally turn.
    As you move the nodes from the main array into the new 2d array, disconnect them from each other in the main array
    This effectively dismantles the main array, but it'll make each line easier.

    Example:
    4--9--2
    |  |  |
    1--6--5
    |  |  |
    3--8--7

    we detect 3 is a corner, pick a direction to be our "top", in this case 1. We also note 8 is the node "below" 3.
    we walk in the direction of 1, check its neighbors. Since neighbor 6 is connected to "lower" node 8, we know it's also "lower"
    this means the next node is 4, as it's 1's neighbor not connected to the lower node.
    As we go, track the first two lower nodes separately. This gives us a basis for starting the next line.
    Also, disconnect each node as we go. That way, on our second line, when checking 8's neighbors we only see 7 and 6,
    and 6 is tracked as the second in the line going the same direction, so mark 7 as our new first "lower" node.

    That will give us a grid where all the nodes are oriented, and only requires passing through the whole list once:
    3--1--4
    |  |  |
    8--6--9
    |  |  |
    7--5--2

    However, we still don't know quite how it's oriented. So, we compare our coords to the ones given:
    we think 1 is (1, 0), clue gives (11,20); we think 2 is (2, 2), clue give (10,22); we think 3 is (0,0), clue give (12,20)
    check the differences between the points:
    1 -> 2 in clue is (-1, 2), we think (1, 2)
    so our X is backwards in clue X direction, and our Y is forwards in clue Y direction
    (X in our space can be Y in clue space)

    Now find the base offset. Our (0, 0) is 3 (assuming it's not one given we calculate its clue coords),
    and it's (-1, 0) away from point 1. So, applying what we know about orientation, that's (+1, 0) in clue coords
    applying that to point 1, we get an offset of (12,20).

    Finally, we think point 7 is (0, 2), which in clue space is (0, 2) away from the origin,
    which we just mapped as (12, 20), so it should be (12, 22)
     */
    int this_node_idx = 0;
    int next_node_idx = 0;
    int previous_node_idx = 0;
    int check_id = 0;
    int lower_node_idx = 0;
    int next_lower_node_idx = 0;
    int first_lower_node_idx = 0;
    int second_lower_node_idx = 0;
    int coords[MAX_NODES][2] = { 0 };
    int x = 0;
    int y = 0;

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

    coords[this_node_idx][0] = x++;
    coords[this_node_idx][1] = y;

    // pick a direction to be positive X. We will figure out which way it really is later
    next_node_idx = g_nodes[this_node_idx].neighbor_ids[0] - 1;
    // the other way is the lower node
    lower_node_idx = g_nodes[this_node_idx].neighbor_ids[1] - 1;
    first_lower_node_idx = lower_node_idx;

    // disconnect this node


    // step forward
    previous_node_idx = this_node_idx;
    this_node_idx = next_node_idx;
    coords[this_node_idx][0] = x++;
    coords[this_node_idx][1] = y;

    // from here, the next node is the one that is not connected to the lower node
    for (int i = 0; i < 4; i++) {
        check_id = g_nodes[this_node_idx].neighbor_ids[i];
        if (check_id != 0 && check_id - 1 != previous_node_idx) {
            // the one that is neighbors with the lower node is the next lower node
            //if (has_neighbor(check_id - 1, lower_node_idx)) {
            //    next_lower_node_idx = check_id - 1;
            //} else {
            //    next_node_idx = check_id - 1;
            //}
        }
    }

    // 

    ret = SUCCESS;
cleanup:
    return ret;
}