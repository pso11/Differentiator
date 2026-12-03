#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "differentiator.h"
#include "tree_dump.h"
#include "count_mode.h"
#include "calc_functions_array.h"
#include "LaTex_tree.h"
#include "teylor_mode.h"
#include "gnuplot.h"
#include "global_array.h"

const int expansion_order = 5;

diff_error_t teylor_mode(tree_t* tree, FILE* file)
{
    diff_error_t error_status = OK;

    fprintf_teylor_intro(file, tree);

    tree_t* tree_array[expansion_order] = {};

    tree_t copied_tree = {};
    error_status = tree_init(&copied_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }
    copied_tree.tree_root = copy_node(tree -> tree_root);

    tree_array[0] = &copied_tree;
    error_status = calc_derivative(file, tree_array);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    tree_t teylor_tree = {};
    error_status = create_teylor_tree(tree_array, &teylor_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    error_status = fwrite_teylor_expansion(file, &teylor_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fprintf_graphics(file, tree, &teylor_tree, tree_array);

    error_status = destroy_tree_array(tree_array, &teylor_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    return error_status;
}

diff_error_t destroy_tree_array(tree_t** tree_array, tree_t* tree)
{
    diff_error_t error_status = OK;

    for (size_t i = 1; i < expansion_order; i++)
    {
        error_status = tree_destroy(tree_array[i]);
        if (error_status)
            return error_status;
        free(tree_array[i]);
    }

    error_status = tree_destroy(tree);
    if (error_status)
        return error_status;

    return error_status;
}

diff_error_t calc_derivative(FILE* file, tree_t** tree_array)
{
    diff_error_t error_status = OK;

    for (size_t i = 0; i < expansion_order - 1; i++)
    {
        tree_array[i + 1] = (tree_t*)calloc(1, sizeof(tree_t));
        error_status = tree_init(tree_array[i + 1]);
        if (error_status)
            return error_status;

        error_status = fwrite_diff_steps(file, tree_array[i + 1], tree_array[i], i + 1);
        if (error_status)
            return error_status;

        error_status = calc_current_node(tree_array[i] -> tree_root);
        if (error_status)
            return error_status;
    }
    error_status = calc_current_node(tree_array[expansion_order - 1] -> tree_root);
    if (error_status)
        return error_status;

    return error_status;
}

diff_error_t create_teylor_tree(tree_t** tree_array, tree_t* teylor_tree)
{
    diff_error_t error_status = OK;

    error_status = tree_init(teylor_tree);
    if (error_status)
        return error_status;

    teylor_tree -> tree_root = connect_tree_array(tree_array, 0);
    if (teylor_tree -> tree_root == NULL)
        return NULL_NODE_GIVEN;

    error_status = remove_unnecessary(teylor_tree -> tree_root, NULL);
    if (error_status)
        return error_status;

    return error_status;
}

tree_node_t* connect_tree_array(tree_t** tree_array, size_t node_num)
{
    tree_node_t* current_node = _MUL(_DIV(_C(tree_array[node_num] -> tree_root), _CONST(factorial(node_num))), _POW(_SUB(_VAR(X), _CONST(var_array[0].value.digit)), _CONST(node_num)));

    if (node_num + 1 >= expansion_order)
        return current_node;

    return _ADD(current_node, connect_tree_array(tree_array, node_num + 1));
}

diff_error_t fprintf_graphics(FILE* file, tree_t* tree, tree_t* teylor_tree, tree_t** tree_array)
{
    diff_error_t error_status = OK;

    fprintf_graphics_intro(file, tree, teylor_tree);

    error_status = plot_polynomial(file, tree, teylor_tree, tree_array);
    if (error_status)
        return error_status;

    return error_status;
}
