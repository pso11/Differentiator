#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "main.h"
#include "LaTex_tree.h"
#include "error_codes.h"
#include "tree_dump.h"
#include "get_tree.h"
#include "global_array.h"
#include "count_mode.h"
#include "calc_functions_array.h"
#include "differentiator.h"
#include "gnuplot.h"

const double INCREMENT = 0.01;

diff_error_t plot_polynomial(tree_t* real_expression, tree_t* teylor_expression)
{
    diff_error_t error_status = OK;

    FILE* gnu = fopen("gnuplot.gn", "w");
    if (!gnu) return CANNOT_OPEN_FILE;
    fprintf(gnu, "set terminal pngcairo size 800,600 enhanced font 'Arial,12'\n"
                 "set output 'plot.png'\n");

    node_data var_value = {};
    size_t i = 0;
    for (; i < 3; i++)
    {
        if (!CHECK_POISON(var_array[i].value.digit))
        {
            var_value.digit = var_array[i].value.digit;
            break;
        }
    }

    const double delta = 1.1;
    double min = 0.0;
    double max = 0.0;
    if (!CHECK_EQUAL(var_value.digit, 0))
    {
        min = var_value.digit - fabs(var_value.digit) * delta;
        max = var_value.digit + fabs(var_value.digit) * delta;
    }
    else
    {
        min = -1.0;
        max = 1.0;
    }

    fprintf(gnu, "set encoding utf8\n"
                 "set grid\n"
                 "set xrange [%lg : %lg]\n", min, max);

    fprintf(gnu, "plot '-' with lines lw 2 lc rgb 'blue' title 'Основное выражение', '-' with lines lw 2 lc rgb 'red' title 'Разложенное выражение'\n");
    for (var_array[i].value.digit = min; var_array[i].value.digit < max; var_array[i].value.digit += INCREMENT)
    {
        tree_t copied_tree = {};
        error_status = tree_init(&copied_tree);
        if (error_status)
            return error_status;
        copied_tree.tree_root = copy_node(real_expression -> tree_root);

        error_status = calc_current_node(copied_tree.tree_root);
        if (error_status)
            return error_status;

        fprintf(gnu, "%lg ", var_array[i].value.digit);
        error_status = fprintf_tree(gnu, &copied_tree);
        if (error_status)
            return error_status;
        fputc('\n', gnu);

        error_status = tree_destroy(&copied_tree);
        if (error_status)
            return error_status;
    }
    fprintf(gnu, "e\n");

    for (var_array[i].value.digit = min; var_array[i].value.digit < max; var_array[i].value.digit += INCREMENT)
    {
        tree_t copied_tree = {};
        error_status = tree_init(&copied_tree);
        if (error_status)
            return error_status;
        copied_tree.tree_root = copy_node(teylor_expression -> tree_root);

        error_status = calc_current_node(copied_tree.tree_root);
        if (error_status)
            return error_status;

        fprintf(gnu, "%lg ", var_array[i].value.digit);
        error_status = fprintf_tree(gnu, &copied_tree);
        if (error_status)
            return error_status;
        fputc('\n', gnu);

        error_status = tree_destroy(&copied_tree);
        if (error_status)
            return error_status;
    }
    fprintf(gnu, "e\n");
    fflush(gnu);

    fclose(gnu);

    system("gnuplot gnuplot.gn");

    var_array[i].value.digit = var_value.digit;

    return error_status;
}
