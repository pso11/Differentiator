#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <direct.h>
#include <io.h>

#include "main.h"
#include "tree_dump.h"
#include "global_array.h"

extern size_t run_number;

#ifdef TREE_DEBUG
diff_error_t tree_veryficator(tree_t* tree)
{
    diff_error_t error_status = OK;

    if (tree == NULL)
        return NULL_POINT_ON_TREE_STRUCT;

    if ((tree -> tree_node_num) < 0)
    {
        FILL_DBG(WRONG_SIZE);
        return WRONG_SIZE;
    }

    if ((tree -> tree_root == NULL) && (tree -> tree_node_num != 0))
    {
        FILL_DBG(WRONG_SIZE);
        return WRONG_SIZE;
    }

    int visited_nodes = 0;
    error_status = node_veryficator(tree -> tree_root, &visited_nodes, tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    return OK;
}

diff_error_t tree_dump(tree_t* tree)
{
    printf("Hiiii, LOOK IN MAIN.LOG\n");

    char* project_dir_path = define_file(run_number, "LOG", "log");

    FILE* file = fopen("main.log", "a+");
    fwrite_txt_dump(tree, file);
    fclose(file);

    size_t dump_num = define_run_number("dump_num.txt");
    char dump_img_name[MAX_PATH_LEN] = {};
    snprintf(dump_img_name, sizeof(dump_img_name), "graphic_dump_%lld.png", dump_num);

    file = fopen("html_log.html", "a+");
    fwrite_html_dump(tree, file, dump_img_name);
    fclose(file);

    _chdir(project_dir_path);
    free(project_dir_path);

    return OK;
}

char* define_file(size_t log_number, const char* main_folder_name, const char* folder_name)
{
    char* project_dir_path = (char*)calloc(MAX_PATH_LEN, sizeof(char));
    _getcwd(project_dir_path, MAX_PATH_LEN);

    char log_dir_path[MAX_PATH_LEN] = {};
    sprintf(log_dir_path, "%s\\%s", project_dir_path, main_folder_name);

    _mkdir(log_dir_path);
    _chdir(log_dir_path);

    char log_name[MAX_PATH_LEN] = {};
    snprintf(log_name, sizeof(log_name), "%s_%lld", folder_name, log_number);

    _mkdir(log_name);
    _chdir(log_name);

    return project_dir_path;
}

void fwrite_stars(size_t number, FILE* file)
{
    for (size_t i = 0; i < number; i++)
        fputc('*', file);
}

void fwrite_txt_dump(const tree_t* tree, FILE* file)
{
    fprintf_beautiful(file, "\nMEET ERROR IN YOUR PROGRAMM READ ALL INFORMATION DOWN\n");

    fprintf_error_inf(tree, file);
    fprintf_tree_data(tree, file);

    fprintf_beautiful(file, "\nEND OF OUR MESSAGE\n");
    fputc('\n', file);
}

void fwrite_html_dump(const tree_t* tree, FILE* html_file, const char* img_file_name)
{
    fprintf(html_file, "<!DOCTYPE html>\n<html>\n<pre style = \"font-size: 20px;\">\n");

    fprintf_error_inf(tree, html_file);
    fprintf_tree_data(tree, html_file);
    fwrite_graph_dump(tree);

    char dot_cmd[MAX_PATH_LEN] = {};
    snprintf(dot_cmd, sizeof(dot_cmd), "dot \"graphic_dump.txt\" -Tpng -o %s", img_file_name);
    system(dot_cmd);

    fputc('\n', html_file);
    fprintf(html_file, "Image:\n");
    fprintf(html_file, "<img src =\"%s\">", img_file_name);
    fprintf_beautiful(html_file, "\nEND OF OUR MESSAGE\n");
    fputc('\n', html_file);

    fprintf(html_file, "</pre>\n</html>");
}

void fprintf_beautiful(FILE* file, const char* string)
{
    fputc('\n', file);
    fwrite_stars(25, file);
    fprintf(file,"%s", string);
    fwrite_stars(25, file);
    fputc('\n', file);
}

void fprintf_error_inf(const tree_t* tree, FILE* file)
{
    const char* error_description_array[] =
    {
        "Everything is OK",
        "Calloc didn't work",
        "You gave NULL pointer on tree structure",
        "You gave not existing node to the function",
        "You gave NULL pointer on file to function",
        "Couldn't open file",
        "Root pointer equals NULL, but number of nodes in tree does not",
        "Right node has wrong parent",
        "Left node has wrong parent",
        "Node has only one NULL baby",
        "Tree has cycle",
        "Root has not NULL parent",
        "Stack error -> check error code"
    };

    fprintf(file, "Error code: [%d] : %s called in: %s:%zu in function: %s : %s:%zu\n\n",
                   tree -> error_code, error_description_array[tree -> error_code], tree -> call_file,
                   tree -> call_line, tree -> function, tree -> file, tree -> line);

    fflush(file);
}

void fprintf_tree_data(const tree_t* tree, FILE* file)
{
    fprintf(file, "YOUR tree: tree_t %s = [%p] created by %s():\n"
                  "root_pointer = %p\n"
                  "number of nodes = %d",
                   tree -> val_name, tree, tree -> birth_function,
                   tree -> tree_root, tree -> tree_node_num);

    fflush(file);
}

diff_error_t node_veryficator(tree_node_t* current_node, int* visited_nodes, tree_t* tree)
{
    diff_error_t error_status = OK;

    ++(*visited_nodes);
    if ((*visited_nodes) > (tree -> tree_node_num))
        return TREE_WITH_CYCLE;

    if (current_node -> right_node != NULL)
    {
        if ((current_node -> right_node) -> parent_node != current_node)
            return WRONG_RIGHT_PARENTNESS;
        else
        {
            error_status = node_veryficator(current_node -> right_node, visited_nodes, tree);
            if (error_status)
                return error_status;
        }
    }

    if (current_node -> left_node != NULL)
    {
        if ((current_node -> left_node) -> parent_node != current_node)
            return WRONG_LEFT_PARENTNESS;
        else
        {
            error_status = node_veryficator(current_node -> left_node, visited_nodes, tree);
            if (error_status)
                return error_status;
        }
    }

    return error_status;
}

diff_error_t fwrite_graph_dump(const tree_t* tree)
{
    diff_error_t error_status = OK;

    if (tree == NULL)
        return NULL_POINT_ON_TREE_STRUCT;

    FILE* graph_file = fopen("graphic_dump.txt", "w");
    if (graph_file == NULL)
        return CANNOT_OPEN_FILE;

    fprintf(graph_file, "digraph tree\n{\n");

    size_t depth = 0;
    fprintf_invis_edges(graph_file, tree, tree -> tree_root, &depth);

    fprintf(graph_file, "node [shape = doubleoctagon, fontsize = 28, fontname = \"Helvetica-Bold\", style = \"bold\", style = filled, fontcolor = \"#FFFF00\", fillcolor = \"#ff0000\"]\n");

    size_t visited_nodes = 0;
    fprintf_nodes(graph_file, &visited_nodes, tree -> tree_root, tree);

    fprintf(graph_file, "}\n");
    fclose(graph_file);

    return error_status;
}

void fprintf_node(FILE* file, tree_node_t* current_node, const char* label_color,
                  const char* stroke_color, double penwidth)
{
    if (current_node -> type == NODE_OP)
    {
        for (size_t i = 0; i < sizeof(op_array) / sizeof(op_array[0]); i++)
        {
            if (op_array[i].code == (current_node -> data).op)
            {
                fprintf(file,  "   \"%p\" [style = filled, fontsize = %lg, fontcolor = \"%s\", fillcolor = \"#b8a6e8\", color = \"%s\", shape = doublecircle, label = \" "
                                    "%s \"];\n", current_node, penwidth, label_color, stroke_color, op_array[i].data);
                break;
            }
        }
    }
    else if (current_node -> type == NODE_VAR)
    {
        for (size_t i = 0; i < sizeof(var_array) / sizeof(var_array[0]); i++)
        {
            if (var_array[i].code == (current_node -> data).var)
            {
                fprintf(file,  "   \"%p\" [style = filled, fontsize = %lg, fontcolor = \"%s\", fillcolor = \"#b1efd1\", color = \"%s\", shape = doublecircle, label = \" "
                                    "%s \"];\n", current_node, penwidth, label_color, stroke_color, var_array[i].data);
                break;
            }
        }
    }
    else
        fprintf(file,  "   \"%p\" [style = filled, fontsize = %lg, fontcolor = \"%s\", fillcolor = \"#f4f6bf\", color = \"%s\", shape = doublecircle, label = \" "
                                    "% " TREE_SPECIFICATOR "\"];\n", current_node, penwidth, label_color, stroke_color, (current_node -> data).digit);

}

void fprintf_edge(FILE* file, tree_node_t* current_node, tree_node_t* linked_node,
                  const char* line_status, const char* edge_color, double penwidth)
{
    fprintf(file,  "   \"%p\" -> \"%p\" [%s, color = \"%s\", penwidth = %lg];\n",
                    current_node, linked_node, line_status, edge_color, penwidth);
}

void fprintf_invis_edges(FILE* file, const tree_t* tree, tree_node_t* current_node, size_t* depth)
{
    (*depth)++;

    if (current_node -> left_node)
    {
        fprintf(file, "\"%p\" -> \"%p\"  [style = invis, weight = 1000, rank = %lld];\n", current_node, current_node -> left_node, *depth);
        fprintf_invis_edges(file, tree, current_node -> left_node, depth);
    }

    if (current_node -> right_node)
    {
        fprintf(file, "\"%p\" -> \"%p\"  [style = invis, weight = 1000, rank = %lld];\n", current_node, current_node -> right_node, *depth);
        fprintf_invis_edges(file, tree, current_node -> right_node, depth);
    }

}

void fprintf_nodes(FILE* file, size_t* visited_nodes, tree_node_t* current_node, const tree_t* tree)
{
    (*visited_nodes)++;
    fprintf_node(file, current_node, "#000000", "#000000", 16.0);

    if (current_node -> right_node)
    {
        fprintf_edge(file, current_node, current_node -> right_node, "dir = both", "#000000", 1.0);
        fprintf_nodes(file, visited_nodes, current_node -> right_node, tree);
    }

    if (current_node -> left_node)
    {
        fprintf_edge(file, current_node, current_node -> left_node, "dir = both", "#000000", 1.0);
        fprintf_nodes(file, visited_nodes, current_node -> left_node, tree);
    }

    fflush(file);
}

#endif
