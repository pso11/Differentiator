#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "main.h"

diff_error_t tree_init(tree_t* tree)
{
    diff_error_t error_status = OK;

    if (tree == NULL)
    {
        FILL_DBG(NULL_POINT_ON_TREE_STRUCT);
        return NULL_POINT_ON_TREE_STRUCT;
    }

    tree -> tree_root = NULL;

    return error_status;
}

diff_error_t tree_destroy(tree_t* tree)
{
    diff_error_t error_status = OK;

    if (tree == NULL)
    {
        FILL_DBG(NULL_POINT_ON_TREE_STRUCT);
        return NULL_POINT_ON_TREE_STRUCT;
    }

    error_status = tree_delete_all_nodes(tree -> tree_root);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    tree -> tree_root = NULL;

    return error_status;
}

diff_error_t tree_delete_all_nodes(tree_node_t* current_node)
{
    diff_error_t error_status = OK;

    if (current_node -> left_node != NULL)
    {
        error_status = tree_delete_all_nodes(current_node -> left_node);
        if (error_status)
            return error_status;
    }

    if (current_node -> right_node != NULL)
    {
        error_status = tree_delete_all_nodes(current_node -> right_node);
        if (error_status)
            return error_status;
    }

    free(current_node);
    current_node = NULL;

    return error_status;
}

size_t define_run_number(const char* file_name)
{
    size_t run_number = 1;

    FILE* file = fopen(file_name, "r");
    if (file == NULL)
    {
        file = fopen(file_name, "w+");
        fprintf(file, "%lld", run_number + 1);
        fclose(file);
        return 1;
    }
    else
        fscanf(file, "%lld", &run_number);
    fclose(file);

    file = fopen(file_name, "w+");
    fprintf(file, "%lld", run_number + 1);
    fclose(file);
    return run_number;
}

size_t ask_user_mode(void)
{
    printf("Выберите что вы хотите сделать с выражением                 \n"
           "(1). Посчитать                      (2). Продифференцировать\n"
           "(3). Разложить по формуле Тейлора   (4). Выйти              \n");

    size_t chosen_mode = 0;
    scanf("%lld", &chosen_mode);

    return chosen_mode;
}

#ifdef TREE_USE_DOUBLE
int compare_doubles(double var1, double var2)
{
    return (fabs(var1 - var2) < 10e-3);
}
#endif


