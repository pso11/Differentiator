#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <direct.h>
#include <io.h>

#include "main.h"
#include "differentiator.h"
#include "tree_dump.h"
#include "count_mode.h"
#include "calc_functions_array.h"
#include "LaTex_tree.h"
#include "teylor_mode.h"

extern size_t run_number;
const int expansion_order = 5;

diff_error_t teylor_mode(tree_t* tree)
{
    diff_error_t error_status = OK;

    fprintf_teylor_intro(tree);

    tree_t* tree_array[expansion_order] = {};
    tree_array[0] = tree;
    for (size_t i = 0; i < expansion_order - 1; i++)
    {
        tree_array[i + 1] = (tree_t*)calloc(1, sizeof(tree_t));
        error_status = tree_init(tree_array[i + 1]);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        error_status = fwrite_diff_steps(tree_array[i + 1], tree_array[i], i + 1);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        error_status = calc_current_node(tree_array[i] -> tree_root);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }
    }
    error_status = calc_current_node(tree_array[expansion_order - 1] -> tree_root);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    error_status = fwrite_teylor_expansion(tree_array, expansion_order);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    for (size_t i = 1; i < expansion_order; i++)
    {
        error_status = tree_destroy(tree_array[i]);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }
        free(tree_array[i]);
    }

    return error_status;
}

