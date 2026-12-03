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

diff_error_t differential_mode(tree_t* tree, FILE* file)
{
    diff_error_t error_status = OK;

    tree_t diff_tree = {};
    error_status = tree_init(&diff_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fprintf_diff_intro(file, tree);

    error_status = fwrite_diff_steps(file, &diff_tree, tree, 1);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fprintf_diff_end(file, &diff_tree, 1);

    error_status = tree_destroy(&diff_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }


    return error_status;
}

diff_error_t fwrite_diff_steps(FILE* file, tree_t* diff_tree, tree_t* start_tree, size_t derivative_number)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\centerline{\\textbf{ПОСЧИТАЕМ %lld-УЮ ПРОИЗВОДНУЮ}}", derivative_number);

    diff_tree -> tree_root = diff_node(file, start_tree -> tree_root);

    error_status = tree_traversal(diff_tree -> tree_root);
    if (error_status)
        return error_status;

    return error_status;
}

tree_node_t* diff_node(FILE* file, tree_node_t* current_node)
{
    if (current_node == NULL)
        return NULL;

    switch (current_node -> type)
    {
        case NODE_CONST: _TEX(_CONST(0));
        case NODE_VAR:   _TEX(_CONST(1));
        case NODE_OP:    switch((current_node -> data).op)
                    {
                        case ADD:   _TEX(_ADD(_DL, _DR));
                        case SUB:   _TEX(_SUB(_DL, _DR));
                        case MUL:   _TEX(_ADD(_MUL(_DL, _CR), _MUL(_DR, _CL)));
                        case DIV:   _TEX(_DIV(_SUB(_MUL(_DL, _CR), _MUL(_DR, _CL)), _MUL(_CR, _CR)));
                        case LN:    _TEX(_DIV(_DL, _CL));
                        case EXP:   _TEX(_MUL(_DL, _EXP(_CL)));
                        case LOG:   _TEX(_DIV(_SUB(_MUL(_DIV(_DR, _CR), _LN(_CL)), _MUL(_DIV(_DL, _CL), _LN(_CR))), _MUL(_LN(_CL), _LN(_CL))));
                        case POW:   if (_TYPE(_R) == NODE_CONST) {
                                        _TEX(_MUL(_MUL(_CR, _POW(_CL, _SUB(_CR, _CONST(1)))), _DL));}
                                    else {
                                        _TEX(_MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_DIV(_DL, _CL), _CR))));}
                        case COS:   _TEX(_MUL(_MUL(_CONST(-1), _SIN(_CL)), _DL));
                        case SIN:   _TEX(_MUL(_COS(_CL), _DL));
                        case TAN:   _TEX(_MUL(_DIV(_CONST(1), _POW(_COS(_CL), _CONST(2))), _DL));
                        case CTAN:  _TEX(_MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SIN(_CL), _CONST(2))), _DL)));
                        case COSH:  _TEX(_MUL(_SINH(_CL), _DL));
                        case SINH:  _TEX(_MUL(_COSH(_CL), _DL));
                        case TANH:  _TEX(_MUL(_DIV(_CONST(1), _POW(_COSH(_CL), _CONST(2))), _DL));
                        case CTANH: _TEX(_MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SINH(_CL), _CONST(2))), _DL)));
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

    if (_R != NULL && _TYPE(_R) == NODE_OP)
    {
        error_status = const_folding(_R, changes);
        if (error_status)
            return error_status;
    }

    if (_L != NULL && _TYPE(_L) == NODE_OP)
    {
        error_status = const_folding(_L, changes);
        if (error_status)
            return error_status;
    }

    if (_R != NULL && _L != NULL)
    {
        if (_TYPE(_R) == NODE_CONST && _TYPE(_L) == NODE_CONST)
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

    if (_R != NULL && _TYPE(_R) == NODE_OP)
    {
        error_status = remove_unnecessary(_R, changes);
        if (error_status)
            return error_status;
    }

    if (_L != NULL && _TYPE(_L) == NODE_OP)
    {
        error_status = remove_unnecessary(_L, changes);
        if (error_status)
            return error_status;
    }

    if (_TYPE(current_node) == NODE_OP)
    {
        if (_L != NULL && _R != NULL && (_TYPE(_L) == NODE_CONST || _TYPE(_R) == NODE_CONST))
        {
            if (_CHECK(MUL, 1, _C_N))      _REMOVE(_C_N, _O_N);
            else if (_CHECK(MUL, 0, _C_N)) _REMOVE(_O_N, _C_N);
            else if (_CHECK(ADD, 0, _C_N)) _REMOVE(_C_N, _O_N);
            else if (_CHECK(POW, 1, _C_N))
            {
                if (_C_N == _R) _REMOVE(_C_N, _O_N);
                else            _REMOVE(_O_N, _C_N);
            }
            else if (_CHECK(POW, 0, _C_N))
            {
                if (_C_N == _R)
                {
                    _REMOVE(_O_N, _C_N);
                    _CHANGE_DATA(current_node, 1);
                }
                else  _REMOVE(_O_N, _C_N);
            }

            else if (_CHECK(DIV, 1, _C_N) && _C_N == _R) _REMOVE(_C_N, _O_N);
            else if (_CHECK(DIV, 0, _C_N) && _C_N == _L) _REMOVE(_O_N, _C_N);
            else if (_CHECK(SUB, 0, _C_N) && _C_N == _R) _REMOVE(_C_N, _O_N);
        }
        else if (_L != NULL && _R == NULL && _TYPE(_L) == NODE_CONST && _CHECK(EXP, 0, _L))
        {
            _REMOVE(_R, _L);
            _CHANGE_DATA(current_node, 1);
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

