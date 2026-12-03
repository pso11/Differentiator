#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <direct.h>
#include <io.h>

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

void define_folder(size_t log_number)
{
    char project_dir_path[MAX_PATH_LEN] = {};
    _getcwd(project_dir_path, MAX_PATH_LEN);

    char log_dir_path[MAX_PATH_LEN] = {};
    sprintf(log_dir_path, "%s\\RUN", project_dir_path);

    _mkdir(log_dir_path);
    _chdir(log_dir_path);

    char log_name[MAX_PATH_LEN] = {};
    snprintf(log_name, sizeof(log_name), "run_%lld", log_number);

    _mkdir(log_name);
    _chdir(log_name);
}

FILE* go_to_tex_folder(const char* file_name)
{
    size_t run_number = define_run_number(file_name);

    define_folder(run_number);

    return fopen("LaTex.tex", "a+");
}

#ifdef TREE_USE_DOUBLE
int compare_doubles(double var1, double var2)
{
    return (fabs(var1 - var2) < 10e-3);
}
#endif


