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

extern size_t run_number;

diff_error_t differential_mode(tree_t* tree)
{
    diff_error_t error_status = OK;

    fprintf_diff_intro(tree);

    tree_t diff_tree = {};
    error_status = tree_init(&diff_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    error_status = fwrite_diff_steps(&diff_tree, tree, 1);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    error_status = tree_destroy(&diff_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    return error_status;
}

diff_error_t fwrite_diff_steps(tree_t* diff_tree, tree_t* start_tree, size_t derivative_number)
{
    diff_error_t error_status = OK;

    char* project_dir_path = define_file(run_number, "LaTex", "tex");
    FILE* file = fopen("LaTex.tex", "a+");
    if (file == NULL)
        return CANNOT_OPEN_FILE;

    fprintf(file, "\\centerline{\\textbf{ПОСЧИТАЕМ %lld-УЮ ПРОИЗВОДНУЮ}}", derivative_number);

    diff_tree -> tree_root = diff_node(file, start_tree -> tree_root);

    fclose(file);
    _chdir(project_dir_path);
    free(project_dir_path);

    error_status = tree_traversal(diff_tree -> tree_root);
    if (error_status)
        return error_status;

    fprintf_diff_end(diff_tree, derivative_number);

    return error_status;
}

tree_node_t* diff_node(FILE* file, tree_node_t* current_node)
{
    if (current_node == NULL)
        return NULL;

    switch (current_node -> type)
    {
        case NODE_CONST: _TEX(file, _CONST(0));
        case NODE_VAR:   _TEX(file, _CONST(1));
        case NODE_OP:    switch((current_node -> data).op)
                    {
                        case ADD:   _TEX(file, _ADD(_DL, _DR));
                        case SUB:   _TEX(file, _SUB(_DL, _DR));
                        case MUL:   _TEX(file, _ADD(_MUL(_DL, _CR), _MUL(_DR, _CL)));
                        case DIV:   _TEX(file, _DIV(_SUB(_MUL(_DL, _CR), _MUL(_DR, _CL)), _MUL(_CR, _CR)));
                        case LN:    _TEX(file, _DIV(_DL, _CL));
                        case EXP:   _TEX(file, _MUL(_DL, _EXP(_CL)));
                        case LOG:   _TEX(file, _DIV(_SUB(_MUL(_DIV(_DR, _CR), _LN(_CL)), _MUL(_DIV(_DL, _CL), _LN(_CR))), _MUL(_LN(_CL), _LN(_CL))));
                        case POW:   _TEX(file, _MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_DIV(_DL, _CL), _CR))));
                        case COS:   _TEX(file, _MUL(_MUL(_CONST(-1), _SIN(_CL)), _DL));
                        case SIN:   _TEX(file, _MUL(_COS(_CL), _DL));
                        case TAN:   _TEX(file, _MUL(_DIV(_CONST(1), _POW(_COS(_CL), _CONST(2))), _DL));
                        case CTAN:  _TEX(file, _MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SIN(_CL), _CONST(2))), _DL)));
                        case COSH:  _TEX(file, _MUL(_SINH(_CL), _DL));
                        case SINH:  _TEX(file, _MUL(_COSH(_CL), _DL));
                        case TANH:  _TEX(file, _MUL(_DIV(_CONST(1), _POW(_COSH(_CL), _CONST(2))), _DL));
                        case CTANH: _TEX(file, _MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SINH(_CL), _CONST(2))), _DL)));
                        default:    return NULL;
                    }
        default: return NULL;
    }
    return NULL;
}

tree_node_t* new_node(node_type_e type, node_data data, tree_node_t* left_node, tree_node_t* right_node)
{
    tree_node_t* new_node = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    if (new_node == NULL)
        return NULL;

    new_node -> left_node = left_node;
    new_node -> right_node = right_node;
    new_node -> type = type;
    new_node -> data = data;

    return new_node;
}

tree_node_t* copy_node(tree_node_t* current_node)
{
    if (current_node == NULL)
        return NULL;

    tree_node_t* new_node = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    if (new_node == NULL)
        return NULL;

    new_node -> type = current_node -> type;
    new_node -> data = current_node -> data;

    if (current_node -> left_node)
        new_node -> left_node = copy_node(current_node -> left_node);
    if (current_node -> right_node)
        new_node -> right_node = copy_node(current_node -> right_node);

    return new_node;
}

diff_error_t tree_traversal(tree_node_t* current_node)
{
    diff_error_t error_status = OK;

    size_t changes = 1;
    while (changes > 0)
    {
        changes = 0;
        error_status = const_folding(current_node, &changes);
        if (error_status)
            return error_status;

        error_status = remove_unnecessary(current_node, &changes);
        if (error_status)
            return error_status;
    }

    return error_status;
}

diff_error_t const_folding(tree_node_t* current_node, size_t* changes)
{
    diff_error_t error_status = OK;

    if (current_node == NULL)
        return NULL_NODE_GIVEN;

    if (current_node -> right_node != NULL && (current_node -> right_node) -> type == NODE_OP)
    {
        error_status = const_folding(current_node -> right_node, changes);
        if (error_status)
            return error_status;
    }

    if (current_node -> left_node != NULL && (current_node -> left_node) -> type == NODE_OP)
    {
        error_status = const_folding(current_node -> left_node, changes);
        if (error_status)
            return error_status;
    }

    if (current_node -> right_node != NULL && current_node -> left_node != NULL)
    {
        if ((current_node -> right_node) -> type == NODE_CONST && (current_node -> left_node) -> type == NODE_CONST)
        {
            error_status = calc_current_node(current_node);
            if (error_status)
                return error_status;

            if (changes != NULL)
                (*changes)++;
        }
    }

    return error_status;
}

diff_error_t remove_unnecessary(tree_node_t* current_node, size_t* changes)
{
    diff_error_t error_status = OK;

    if (current_node == NULL)
        return NULL_NODE_GIVEN;

    if (current_node -> right_node != NULL && (current_node -> right_node) -> type == NODE_OP)
    {
        error_status = remove_unnecessary(current_node -> right_node, changes);
        if (error_status)
            return error_status;
    }

    if (current_node -> left_node != NULL && (current_node -> left_node) -> type == NODE_OP)
    {
        error_status = remove_unnecessary(current_node -> left_node, changes);
        if (error_status)
            return error_status;
    }

    tree_node_t* left_node  = current_node -> left_node;
    tree_node_t* right_node = current_node -> right_node;

    if (current_node -> type == NODE_OP)
    {
        if (left_node != NULL && right_node != NULL && (left_node -> type == NODE_CONST || right_node -> type == NODE_CONST))
        {
            tree_node_t* const_node = (left_node -> type == NODE_CONST) ? left_node  : right_node;
            tree_node_t* other_node = (left_node -> type == NODE_CONST) ? right_node : left_node;

            if ((current_node -> data).op == MUL && CHECK_EQUAL((const_node -> data).digit, 1))
                error_status = fold_node(current_node, const_node, other_node, changes);
            else if ((current_node -> data).op == MUL && CHECK_EQUAL((const_node -> data).digit, 0))
                error_status = fold_node(current_node, other_node, const_node, changes);

            else if ((current_node -> data).op == ADD && CHECK_EQUAL((const_node -> data).digit, 0))
                error_status = fold_node(current_node, const_node, other_node, changes);

            else if ((current_node -> data).op == POW && CHECK_EQUAL((const_node -> data).digit, 1))
            {
                if (const_node == right_node)
                    error_status = fold_node(current_node, const_node, other_node, changes);
                else
                    error_status = fold_node(current_node, other_node, const_node, changes);
            }

            else if ((current_node -> data).op == POW && CHECK_EQUAL((const_node -> data).digit, 0))
            {
                if (const_node == right_node)
                {
                    error_status = fold_node(current_node, other_node, const_node, changes);
                    (current_node -> data).digit = 1;
                }
                else
                    error_status = fold_node(current_node, other_node, const_node, changes);
            }

            else if ((current_node -> data).op == DIV && CHECK_EQUAL((const_node -> data).digit, 1))
            {
                if (const_node == right_node)
                    error_status = fold_node(current_node, const_node, other_node, changes);
            }
            else if ((current_node -> data).op == DIV && CHECK_EQUAL((const_node -> data).digit, 0))
            {
                if (const_node == left_node)
                    error_status = fold_node(current_node, other_node, const_node, changes);
            }
            else if ((current_node -> data).op == SUB && CHECK_EQUAL((const_node -> data).digit, 0))
            {
                if (const_node == right_node)
                    error_status = fold_node(current_node, const_node, other_node, changes);
            }
        }
        else if (left_node != NULL && right_node == NULL && left_node -> type == NODE_CONST)
        {
            if ((current_node -> data).op == EXP && CHECK_EQUAL((left_node -> data).digit, 0))
            {
                error_status = fold_node(current_node, right_node, left_node, changes);
                    (current_node -> data).digit = 1;
            }
        }
    }

    return error_status;

}

diff_error_t fold_node(tree_node_t* current_node, tree_node_t* removable, tree_node_t* tight_up, size_t* changes)
{
    diff_error_t error_status = OK;

    if (current_node == NULL || removable == NULL || tight_up == NULL)
        return NULL_NODE_GIVEN;

    if (changes != NULL)
        (*changes)++;

    if (removable != NULL)
    {
        error_status = tree_delete_all_nodes(removable);
        if (error_status)
            return error_status;
    }

    current_node -> type = tight_up -> type;
    current_node -> data = tight_up -> data;


    current_node -> left_node = tight_up -> left_node;
    current_node -> right_node = tight_up -> right_node;

    free(tight_up);

    return error_status;
}

