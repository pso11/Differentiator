#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys\stat.h>
#include <math.h>

#include "get_tree.h"
#include "main.h"
#include "global_array.h"

diff_error_t get_tree(const char* file_name, tree_t* tree)
{
    diff_error_t error_status = OK;

    if (tree == NULL)
    {
        FILL_DBG(NULL_POINT_ON_TREE_STRUCT);
        return NULL_POINT_ON_TREE_STRUCT;
    }

    if (no_or_empty_file_created(file_name))
    {
        printf("Вы не ввели выражение\n");
        return error_status;
    }

    FILE* file = fopen(file_name, "r");
    char* tree_buffer = create_file_buffer(file_name, file);
    if (tree_buffer == NULL)
    {
        FILL_DBG(NULL_POINT_FROM_CALLOC);
        return NULL_POINT_FROM_CALLOC;
    }
    fclose(file);

    size_t buffer_position = 0;
    error_status = fill_tree_structure(tree -> tree_root, tree, tree_buffer, &buffer_position);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    free(tree_buffer);

    TREE_VERYFICATION(tree);

    return error_status;
}

char* create_file_buffer(const char* file_name, FILE* file)
{
    size_t file_size = define_file_size(file_name);
    char* text_buffer = (char*)calloc(file_size + 1, sizeof(char));
    if (text_buffer == NULL)
        return text_buffer;

    size_t file_elem_number = fread(text_buffer, sizeof(char), file_size, file);
    text_buffer[file_elem_number] = '\0';

    return text_buffer;
}

size_t define_file_size(const char* file_name)
{
    struct stat buff = {};
    stat(file_name, &buff);
    return buff.st_size;
}

diff_error_t fill_tree_structure(tree_node_t* current_node, tree_t* tree, const char* tree_buffer, size_t* buffer_position)
{
    diff_error_t error_status = OK;

    while (tree_buffer[*buffer_position] == ' ')
        (*buffer_position)++;

    int temp_increment = 0;
    if (tree_buffer[*buffer_position] == '(')
    {
        char data_buffer[MAX_DATA_LEN] = {};
        sscanf(tree_buffer + *buffer_position + 1, "%s%n", data_buffer, &temp_increment);
        (*buffer_position) += temp_increment + 2;

        tree_node_t* node_pointer = 0;
        error_status = create_one_node(&node_pointer, data_buffer, tree, current_node);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }
        tree -> tree_node_num++;

        error_status = fill_tree_structure(node_pointer, tree, tree_buffer, buffer_position);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        error_status = fill_tree_structure(node_pointer, tree, tree_buffer, buffer_position);
        if (error_status)
        {
            FILL_DBG(error_status);
            return error_status;
        }

        if (tree_buffer[*buffer_position] == ')')
            *buffer_position += 1;
    }
    else if (tree_buffer[*buffer_position] == 'n')
        *buffer_position += 3;

    return error_status;
}

int no_or_empty_file_created(const char* file_name)
{
    struct stat buff = {};
    if (stat(file_name, &buff) == -1)
        return 1;
    else if (buff.st_size == 0)
        return 1;
    else return 0;
}

diff_error_t create_one_node(tree_node_t** node_to_create, const char* data_buffer, tree_t* tree, tree_node_t* current_node)
{
    diff_error_t error_status = OK;

    *node_to_create = (tree_node_t*)calloc(1, sizeof(tree_node_t));
    if (*node_to_create == NULL)
        return NULL_POINT_FROM_CALLOC;

    error_status = link_nodes(tree, *node_to_create, current_node);
    if (error_status)
        return error_status;

    error_status = fill_node(*node_to_create, data_buffer);
    if (error_status)
        return error_status;

    if ((*node_to_create) -> type == NODE_VAR && CHECK_POISON((tree -> var_array)[((*node_to_create) -> data).var - 1]))
    {
        size_t i = 0;
        for (; i < sizeof(var_array) / sizeof(var_array[0]); i++)
        {
            if (((*node_to_create) -> data).var == var_array[i].code)
                break;
        }
        printf("Enter the value of %s: ", var_array[i].data);
        scanf("%" TREE_SPECIFICATOR, &(tree -> var_array)[((*node_to_create) -> data).var - 1]);
    }

    return error_status;
}

diff_error_t link_nodes(tree_t* tree, tree_node_t* node_pointer, tree_node_t* current_node)
{
    if (tree == NULL)
        return NULL_POINT_ON_TREE_STRUCT;

    if (tree -> tree_root == NULL)
    {
        tree -> tree_root = node_pointer;
        (tree -> tree_root) -> parent_node = NULL;
    }
    else
    {
        if (current_node -> left_node == NULL)
        {
            current_node -> left_node = node_pointer;
            (current_node -> left_node) -> parent_node = current_node;
        }
        else
        {
            current_node -> right_node = node_pointer;
            (current_node -> right_node) -> parent_node = current_node;
        }
    }

    return OK;
}

diff_error_t fill_node(tree_node_t* node_pointer, const char* data_buffer)
{
    if (node_pointer == NULL || data_buffer == NULL)
        return NULL_NODE_GIVEN;

    if (isalpha(data_buffer[0]) && data_buffer[1] == '\0')
    {
        node_pointer -> type = NODE_VAR;

        for (size_t i = 0; i < sizeof(var_array) / sizeof(var_array[0]); i++)
        {
            if (!strcmp(data_buffer, var_array[i].data))
            {
                (node_pointer -> data).var = var_array[i].code;
                break;
            }
        }
    }
    else if (isdigit(data_buffer[0]))
    {
        node_pointer -> type = NODE_CONST;

        sscanf(data_buffer, "%" TREE_SPECIFICATOR, &((node_pointer -> data).digit));
    }
    else
    {
        node_pointer -> type = NODE_OP;

        for (size_t i = 0; i < sizeof(op_array) / sizeof(op_array[0]); i++)
        {
            if (!strcmp(data_buffer, op_array[i].data))
            {
                (node_pointer -> data).op = op_array[i].code;
                break;
            }
        }
    }

    return OK;
}
