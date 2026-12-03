#pragma once

#include "error_codes.h"

tree_node_t* diff_node(FILE* file, tree_node_t* current_node);
tree_node_t* new_node(node_type_e type, node_data data, tree_node_t* left_node, tree_node_t* right_node);
diff_error_t differential_mode(tree_t* tree, FILE* file);
tree_node_t* copy_node(tree_node_t* current_node);
diff_error_t tree_traversal(tree_node_t* current_node);
diff_error_t const_folding(tree_node_t* current_node, size_t* changes);
diff_error_t fold_node(tree_node_t* current_node, tree_node_t* removable, tree_node_t* tight_up, size_t* changes);
diff_error_t remove_unnecessary(tree_node_t* current_node, size_t* changes);
diff_error_t fprintf_diff_end(tree_t* tree);
diff_error_t fwrite_diff_steps(FILE* file, tree_t* diff_tree, tree_t* start_tree, size_t derivative_number);

#define _ADD(arg_1, arg_2) new_node(NODE_OP, (node_data){.op = ADD}, arg_1, arg_2)
#define _MUL(arg_1, arg_2) new_node(NODE_OP, (node_data){.op = MUL}, arg_1, arg_2)
#define _DIV(arg_1, arg_2) new_node(NODE_OP, (node_data){.op = DIV}, arg_1, arg_2)
#define _SUB(arg_1, arg_2) new_node(NODE_OP, (node_data){.op = SUB}, arg_1, arg_2)
#define _LN(arg_1) new_node(NODE_OP, (node_data){.op = LN}, arg_1, NULL)
#define _EXP(arg_1) new_node(NODE_OP, (node_data){.op = EXP}, arg_1, NULL)
#define _POW(arg_1, arg_2) new_node(NODE_OP, (node_data){.op = POW}, arg_1, arg_2)
#define _SIN(arg_1) new_node(NODE_OP, (node_data){.op = SIN}, arg_1, NULL)
#define _SINH(arg_1) new_node(NODE_OP, (node_data){.op = SINH}, arg_1, NULL)
#define _COSH(arg_1) new_node(NODE_OP, (node_data){.op = COSH}, arg_1, NULL)
#define _COS(arg_1) new_node(NODE_OP, (node_data){.op = COS}, arg_1, NULL)
#define _DR diff_node(file, current_node -> right_node)
#define _DL diff_node(file, current_node -> left_node)
#define _CL copy_node(current_node -> left_node)
#define _CR copy_node(current_node -> right_node)
#define _C(arg_1) copy_node(arg_1)
#define _CONST(arg_1) new_node(NODE_CONST, (node_data){.digit = arg_1}, NULL, NULL)
#define _VAR(arg_1) new_node(NODE_VAR, (node_data){.var = arg_1}, NULL, NULL)
#define _R current_node -> right_node
#define _L current_node -> left_node
#define _REMOVE(arg_1, arg_2) fold_node(current_node, arg_1, arg_2, changes)
#define _CHECK(arg_1, arg_2, arg_3) (current_node -> data).op == arg_1 && CHECK_EQUAL((arg_3 -> data).digit, arg_2)
#define _TYPE(arg_1) arg_1 -> type
#define _C_N ((_TYPE(_L) == NODE_CONST) ? _L  : _R)
#define _O_N ((_TYPE(_L) == NODE_CONST) ? _R : _L)
#define _CHANGE_DATA(arg_1, arg_2) (arg_1 -> data).digit = arg_2

#define _TEX(new_node)                                                             \
        {                                                                          \
            diff_error_t error_status = OK;                                        \
            tree_node_t* result_node = new_node;                                   \
            if (file != NULL)                                                      \
            {                                                                      \
                fprintf(file, "\\[(");                                             \
                error_status = fprintf_current_node(file, current_node);           \
                if (error_status)                                                  \
                    return NULL;                                                   \
                fprintf(file, ")' =");                                             \
                tree_traversal(result_node);                                       \
                error_status = fprintf_current_node(file, result_node);            \
                if (error_status)                                                  \
                    return NULL;                                                   \
                fprintf(file, "\\]");                                              \
            }                                                                      \
            return result_node;                                                    \
        }
