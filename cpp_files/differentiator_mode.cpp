#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "main.h"
#include "differentiator.h"
#include "tree_dump.h"


diff_error_t differential_mode(tree_t* tree)
{
    diff_error_t error_status = OK;

    tree_t diff_tree = {};
    error_status = tree_init(&diff_tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    diff_tree.tree_root = diff_node(tree -> tree_root);

    tree_dump(&diff_tree);

    error_status = tree_destroy(&diff_tree);

    return error_status;
}

tree_node_t* diff_node(tree_node_t* current_node)
{
    if (current_node == NULL)
        return NULL;

    switch (current_node -> type)
    {
        case NODE_CONST: return _CONST(0);
        case NODE_VAR:   return _CONST(1);
        case NODE_OP:    switch((current_node -> data).op)
                    {
                        case ADD:   return _ADD(_DL, _DR);
                        case SUB:   return _SUB(_DL, _DR);
                        case MUL:   return _ADD(_MUL(_DL, _CR), _MUL(_DR, _CL));
                        case DIV:   return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_DR, _CL)), _MUL(_CR, _CR));
                        case LN:    return _DIV(_DL, _CL);
                        case EXP:   return _MUL(_DL, _EXP(_CL));
                        case LOG:   return _DIV(_SUB(_MUL(_DIV(_DR, _CR), _LN(_CL)), _MUL(_DIV(_DL, _CL), _LN(_CR))), _MUL(_LN(_CL), _LN(_CL)));
                        case POW:   return _MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_DIV(_DL, _CL), _CR)));
                        case COS:   return _MUL(_MUL(_CONST(-1), _SIN(_CL)), _DL);
                        case SIN:   return _MUL(_COS(_CL), _DL);
                        case TAN:   return _MUL(_DIV(_CONST(1), _POW(_COS(_CL), _CONST(2))), _DL);
                        case CTAN:  return _MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SIN(_CL), _CONST(2))), _DL));
                        case COSH:  return _MUL(_SINH(_CL), _DL);
                        case SINH:  return _MUL(_COSH(_CL), _DL);
                        case TANH:  return _MUL(_DIV(_CONST(1), _POW(_COSH(_CL), _CONST(2))), _DL);
                        case CTANH: return _MUL(_CONST(-1), _MUL(_DIV(_CONST(1), _POW(_SINH(_CL), _CONST(2))), _DL));
                    }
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
