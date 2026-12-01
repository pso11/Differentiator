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

diff_error_t fprintf_tex(tree_t* tree, size_t mode)
{
    diff_error_t error_status = OK;

    char* project_dir_path = define_file(run_number, "LaTex", "tex");

    FILE* file = fopen("LaTex.tex", "a+");
    if (file == NULL)
        return CANNOT_OPEN_FILE;

    if (no_or_empty_file_created("LaTex.tex"))
        fwrite_tex_intro(file);

    fprintf_mode_inf(file, tree, mode);

    if (mode == 4)
    {
        fwrite_tex_end(file);
        fclose(file);

        system("pdflatex -interaction=nonstopmode LaTex.tex");
    }
    else
        fclose(file);

    _chdir(project_dir_path);
    free(project_dir_path);

    return error_status;
}

diff_error_t fwrite_tex_intro(FILE* file)
{
    diff_error_t error_status = OK;


    fprintf(file, "\\documentclass[a4paper, 16pt]{article}\n"
                  "\\usepackage[utf8]{inputenc}\n"
                  "\\usepackage[T2A]{fontenc}\n"
                  "\\usepackage[russian]{babel}\n"
                  "\\usepackage[left=2cm, right=2cm, top=2cm, bottom=2cm]{geometry}\n"
                  "\\begin{document}");
    fprintf(file, "{\\centering ТЕХОСМОТР ФУНКЦИИ С ВЛАДИМИРОМ ШМИДТОМ\n\n"
                  "МЕДИК-МЕХАНИК СТУДЕНТ КАЗАРМЫ НОМЕР 612 \n\nПШЕНИЧНАЯ СОФИЯ\\newpage}\n");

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
    if (error_status)
        return error_status;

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

diff_error_t fprintf_mode_inf(FILE* file, tree_t* tree, size_t mode)
{
    diff_error_t error_status = OK;

    if (mode == 0)
    {
        fprintf(file, "\\newpage\n\n\\section{ОСНОВНОЕ ВЫРАЖЕНИЕ\n}");
        error_status = fprintf_tree(file, tree);
        if (error_status)
            return error_status;
    }
    else if (mode == 1)
    {
        fprintf(file, "\\section{СЧИТАЛКА\n}"
                      " И так, сейчас мы посчитаем значение выражение:\n\n");

        for (size_t i = 0; i < 3; i++)
        {
            if (!CHECK_POISON((tree -> var_array)[i]))
                fprintf(file, "\\[ %s = %" TREE_SPECIFICATOR "\\]\n\n", var_array[i].data, tree -> var_array[i]);
        }

        fprintf(file, "\\[ y(x) = ");
        error_status = fprintf_tree(file, tree);
        if (error_status)
            return error_status;
        fprintf(file, "\\]");
    }
    else if (mode == 2)
    {
        if (tree -> tree_root != NULL)
        {
            fprintf(file, "\\[ y(x)' = ");
            error_status = fprintf_tree(file, tree);
            if (error_status)
                return error_status;
            fprintf(file, "\\]");
        }
        else
            fprintf(file, "\\section{ДИФФЕРЕНЦИРУЕМ\n}"
                          " И так, сейчас мы будем считать нашу любимую экспоненточку\n\n");
    }
    else if (mode == 4)
        return error_status;

    return error_status;
}
