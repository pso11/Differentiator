#include <stdio.h>
#include <stdlib.h>
#include <direct.h>
#include <io.h>

#include "main.h"
#include "LaTex_tree.h"
#include "error_codes.h"
#include "tree_dump.h"
#include "get_tree.h"
#include "global_array.h"

extern size_t run_number;

diff_error_t fprintf_tex(tree_t* tree, const char* mode_message)
{
    diff_error_t error_status = OK;

    char* project_dir_path = define_file(run_number, "LaTex", "tex");

    FILE* file = fopen("LaTex.tex", "a+");
    if (file == NULL)
        return CANNOT_OPEN_FILE;

    if (no_or_empty_file_created("LaTex.tex"))
        fwrite_tex_intro(file);

    if (mode_message != NULL)
        fprintf(file, "%s", mode_message);

    error_status = fprintf_tree(file, tree);
    if (error_status)
    {
        FILL_DBG(error_status);
        return error_status;
    }

    fwrite_tex_end(file);

    fclose(file);

    system("pdflatex -interaction=nonstopmode LaTex.tex");
    _chdir(project_dir_path);

    free(project_dir_path);

    return error_status;
}

diff_error_t fwrite_tex_intro(FILE* file)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\documentclass{article}\n"
                   "\\usepackage[utf8]{inputenc}\n"
                   "\\usepackage[russian]{babel}\n\n"
                   "\\begin{document}");
    fprintf(file, "И так, сегодня мы будем решать, считать и вообще насиловать введённое вами выражение: \n");

    return error_status;
}

diff_error_t fwrite_tex_end(FILE* file)
{
    if (file == NULL)
        return NULL_FILE_POINT;

    fprintf(file, "\\end{document}\n");

    return OK;
}

diff_error_t fprintf_tree(FILE* file, tree_t* tree)
{
    diff_error_t error_status = OK;

    error_status = fprintf_current_node(file, tree -> tree_root);

    return error_status;
}

diff_error_t fprintf_current_node(FILE* file, tree_node_t* current_node)
{
    if (current_node == NULL)
        return NULL_NODE_GIVEN;

    if (current_node -> right_node == NULL && current_node -> left_node == NULL)
    {
        if (current_node -> type == NODE_CONST)
            fprintf(file, "%" TREE_SPECIFICATOR, (current_node -> data).digit);
        else if (current_node -> type == NODE_VAR)
        {
            for (size_t i = 0; i < sizeof(var_array) / sizeof(var_array[0]); i++)
            {
                if ((current_node -> data).var == var_array[i].code)
                {
                    fprintf(file, "%s", var_array[i].data);
                    break;
                }
            }
        }
    }
    else if ((current_node -> right_node == NULL && current_node -> left_node != NULL) ||
             (current_node -> data).op == DIV || (current_node -> data).op == LOG)
    {
        if ((current_node -> data).op == DIV)
            fprintf(file, "\\frac{");
        else if ((current_node -> data).op == LOG)
            fprintf(file, "\\log_{");
        else
        {
            for (size_t i = 0; i < sizeof(op_array) / sizeof(op_array[0]); i++)
            {
                if ((current_node -> data).op == op_array[i].code)
                {
                    fprintf(file, "%s", op_array[i].data);
                    break;
                }
            }
            fprintf(file, "(");
        }

        if (current_node -> left_node) fprintf_current_node(file, current_node -> left_node);

        if ((current_node -> data).op == DIV)
            fprintf(file, "}{");
        else if ((current_node -> data).op == LOG)
            fprintf(file, "} (");

        if (current_node -> right_node) fprintf_current_node(file, current_node -> right_node);

        if ((current_node -> data).op == DIV)
            fprintf(file, "}");
        else
            fprintf(file, ")");

    }
    else
    {
        if ((current_node -> data).op != MUL)
            fprintf(file, "(");

        if (current_node -> left_node) fprintf_current_node(file, current_node -> left_node);

        if ((current_node -> data).op == POW)
            fprintf(file, ")");

        if ((current_node -> data).op == MUL)
            fprintf(file, "\\cdot");
        else
        {
            for (size_t i = 0; i < sizeof(op_array) / sizeof(op_array[0]); i++)
            {
                if ((current_node -> data).op == op_array[i].code)
                {
                    fprintf(file, "%s", op_array[i].data);
                    break;
                }
            }
        }

        if ((current_node -> data).op == POW)
            fprintf(file, "{");

        if (current_node -> right_node) fprintf_current_node(file, current_node -> right_node);

        if ((current_node -> data).op == POW)
            fprintf(file, "}");
        else if ((current_node -> data).op != MUL)
            fprintf(file, ")");
    }

    return OK;
}
