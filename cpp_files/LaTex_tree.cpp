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

diff_error_t fwrite_tex_intro(FILE* file)
{
    diff_error_t error_status = OK;


    fprintf(file, "\\documentclass[a4paper, 16pt]{article}\n"
                  "\\usepackage[utf8]{inputenc}\n"
                  "\\usepackage[T2A]{fontenc}\n"
                  "\\usepackage[russian]{babel}\n"
                  "\\usepackage[left=2cm, right=2cm, top=2cm, bottom=2cm]{geometry}\n"
                  "\\usepackage{pgfplots}"
                  "\\pgfplotsset{compat=1.18}"
                  "\\usepackage{amsmath}\n"
                  "\\sloppy\n"
                  "\\binoppenalty=10\n"
                  "\\relpenalty=10\n"
                  "\\let\\oldcdot\\cdot\n"
                  "\\renewcommand{\\cdot}{\\oldcdot\\allowbreak}\n"
                  "\\mathchardef\\pluscode=\\mathcode`\\+\n"
                  "\\mathcode`\\+=\"8000\n"
                  "{\\catcode`\\+=\\active \\gdef+{\\pluscode\\allowbreak}}\n"
                  "\\renewcommand{\\[}{\\begin{center}$}\n"
                  "\\renewcommand{\\]}{$\\end{center}}\n"
                  "\\begin{document}");
    fprintf(file, "{\\centering ТЕХОСМОТР ФУНКЦИИ С ВЛАДИМИРОМ ШМИДТОМ\n\n"
                  "МЕДИК-МЕХАНИК СТУДЕНТ КАЗАРМЫ НОМЕР 612 \n\nПШЕНИЧНАЯ СОФИЯ\\newpage}\n");

    fflush(file);

    return error_status;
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
            fprintf(file, "%s", var_array[(current_node -> data).var - 1].data);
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
            fprintf(file, "%s", op_array[(current_node -> data).op - 1].data);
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
            fprintf(file, "\\cdot ");
        else
            fprintf(file, "%s", op_array[(current_node -> data).op - 1].data);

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

diff_error_t fprintf_count_intro_tex(FILE* file, tree_t* tree)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\section{СЧИТАЛКА}"
                  "Посчитаем наше выражение:");

    for (size_t i = 0; i < 3; i++)
    {
        if (!CHECK_POISON(var_array[i].value.digit))
            fprintf(file, "\\[%s = %" TREE_SPECIFICATOR "\\]\n\n", var_array[i].data, var_array[i].value.digit);
    }

    fprintf(file, "\\[y(x) = ");
    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, " = ");

    return error_status;
}

diff_error_t fprintf_count_result_tex(FILE* file, tree_t* tree)
{
    diff_error_t error_status = OK;

    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    return error_status;
}

diff_error_t fprintf_tex_end(FILE* file)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\end{document}\n");
    fclose(file);

    system("pdflatex -interaction=nonstopmode LaTex.tex");
    system("code LaTex.pdf");

    fclose(file);

    return error_status;
}

diff_error_t fprintf_diff_intro(FILE* file, tree_t* tree)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\section{ДИФФЕРЕНЦИАТОР}"
                  "Продифференцируем наше выражение:");

    fprintf(file, "\\[y(x) = ");
    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    return error_status;
}

diff_error_t fprintf_diff_end(FILE* file, tree_t* tree, size_t derivative_number)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\textbf{\\centerline{ГОТОВАЯ %lld ПРОИЗВОДНАЯ}}\n\n\\[y(x)^{(%lld)} = ", derivative_number, derivative_number);
    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    return error_status;
}

diff_error_t fprintf_teylor_intro(FILE* file, tree_t* tree)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\section{РАЗЛОЖЕНИЕ ПО ТЕЙЛОРУ}");

    fprintf(file, "\\[y(x) = ");
    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    return error_status;
}

diff_error_t fwrite_teylor_expansion(FILE* file, tree_t* tree)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\textbf{\\centerline{РАЗЛОЖЕНИЕ}}\n\n\\[y(x) = ");

    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    return error_status;
}

size_t factorial(size_t number)
{
    if (number == 0)
        return 1;
    else
        return factorial(number - 1) * number;

}

diff_error_t fprintf_graphics_intro(FILE* file, tree_t* tree, tree_t* teylor_tree)
{
    diff_error_t error_status = OK;

    fprintf(file, "\\newpage\\section{ГРАФИКА}}\n\n\\[y(x) = ");

    error_status = fprintf_tree(file, tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    fprintf(file, "\\[y(x) = ");
    error_status = fprintf_tree(file, teylor_tree);
    if (error_status)
        return error_status;
    fprintf(file, "\\]");

    return error_status;
}

void input_tex_image(FILE* file, const char* file_name, node_data value)
{
    fprintf(file, "\\begin{center}"
                  "\\centering"
                  "\\includegraphics[width=0.85\\textwidth]{%s}"
                  "\\caption{\n\nГрафик функции и многочлена Тейлора в точке \\[x = %" TREE_SPECIFICATOR "\\]}"
                  "\\end{center}", file_name, value.digit);
}
