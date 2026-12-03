//проверка на бесркнечные едоупстимые значения

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "main.h"
#include "count_mode.h"
#include "calc_functions_array.h"
#include "LaTex_tree.h"
#include "global_array.h"
#include "differentiator.h"

diff_error_t calc_expr(tree_t* tree, FILE* file)
{
    diff_error_t error_status = OK;

    fprintf_count_intro_tex(file, tree);

    tree_t calculated_tree = {};
    error_status = tree_init(&calculated_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }
    calculated_tree.tree_root = copy_node(tree -> tree_root);

    error_status = calc_current_node(calculated_tree.tree_root);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fprintf_count_result_tex(file, &calculated_tree);

    return error_status;
}

diff_error_t calc_current_node(tree_node_t* current_node)
{
    diff_error_t error_status = OK;

    if (current_node == NULL)
        return NULL_NODE_GIVEN;

    if ((current_node -> left_node != NULL) && ((current_node -> left_node) -> type == NODE_OP))
    {
        error_status = calc_current_node(current_node -> left_node);
        if (error_status)
            return error_status;
    }

    if ((current_node -> right_node != NULL) && ((current_node -> right_node) -> type == NODE_OP))
    {
        error_status = calc_current_node(current_node -> right_node);
        if (error_status)
            return error_status;
    }

    tree_elem_t operand_1 = POISON;
    tree_elem_t operand_2 = POISON;
    tree_elem_t result = POISON;

    error_status = get_operands(current_node, &operand_1, &operand_2);
    if (error_status)
        return error_status;

    result = function_array[(current_node -> data).op - 1](operand_1, operand_2);

    error_status = change_cur_node(current_node, result);
    if (error_status)
        return error_status;

    return error_status;
}

diff_error_t get_operands(tree_node_t* current_node, tree_elem_t* operand_1, tree_elem_t* operand_2)
{
    diff_error_t error_status = OK;

    if (current_node == NULL)
        return NULL_NODE_GIVEN;

    if ((current_node -> left_node) -> type == NODE_VAR)
        *operand_1 = var_array[((current_node -> left_node) -> data).var - 1].value.digit;
    else
        *operand_1 = ((current_node -> left_node) -> data).digit;

    if (current_node -> right_node == NULL)
        *operand_2 = POISON;
    else if ((current_node -> right_node) -> type == NODE_VAR)
        *operand_2 = var_array[((current_node -> right_node) -> data).var - 1].value.digit;
    else
        *operand_2 = ((current_node -> right_node) -> data).digit;

    return error_status;
}

diff_error_t change_cur_node(tree_node_t* current_node, tree_elem_t result)
{
    diff_error_t error_status = OK;

    if (current_node -> left_node)
    {
        free(current_node -> left_node);
        current_node -> left_node = NULL;
    }

    if (current_node -> right_node)
    {
        free(current_node -> right_node);
        current_node -> right_node = NULL;
    }

    current_node -> type = NODE_CONST;
    (current_node -> data).digit = result;

    return error_status;
}

tree_elem_t tree_add(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 + operand_2;
}

tree_elem_t tree_subt(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 - operand_2;
}

tree_elem_t tree_div(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 / operand_2;
}

tree_elem_t tree_mult(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return operand_1 * operand_2;
}

tree_elem_t tree_cos(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return cos(operand_1);
}

tree_elem_t tree_tan(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return tan(operand_1);
}

tree_elem_t tree_sin(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return sin(operand_1);
}

tree_elem_t tree_ctan(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return 1 / tan(operand_1);
}

tree_elem_t tree_pow(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return pow(operand_1, operand_2);
}

tree_elem_t tree_sinh(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return sinh(operand_1);
}

tree_elem_t tree_cosh(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return cosh(operand_1);
}

tree_elem_t tree_tanh(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return tanh(operand_1);
}

tree_elem_t tree_ctanh(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return 1 / tanh(operand_1);
}

tree_elem_t tree_log(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return log(operand_2) / log(operand_1);
}

tree_elem_t tree_ln(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return log(operand_1);
}

tree_elem_t tree_exp(tree_elem_t operand_1, tree_elem_t operand_2)
{
    return tree_pow(M_E, operand_1);
}
