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
const double DELTA = 1.1;

diff_error_t plot_polynomial(FILE* file, tree_t* real_expression, tree_t* teylor_expression, tree_t** tree_array)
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

    double min_x = 0.0;
    double max_x = 0.0;
    determine_x_limits(&min_x, &max_x, var_array[i].value);

    error_status = fprintf_plot_inf(gnu, min_x, max_x, &var_array[i].value, real_expression, teylor_expression, tree_array);
    if (error_status)
        return error_status;
    fclose(gnu);

    var_array[i].value.digit = var_value.digit;

    system("gnuplot gnuplot.gn");

    input_tex_image(file, "plot.png", var_value);

    return error_status;
}

void determine_x_limits(double* min, double* max, node_data point)
{
    if (!CHECK_EQUAL(point.digit, 0))
    {
        *min = point.digit - fabs(point.digit) * DELTA;
        *max = point.digit + fabs(point.digit) * DELTA;
    }
    {
        *min = point.digit - DELTA;
        *max = point.digit + DELTA;
    }
}

diff_error_t fprintf_plot_inf(FILE* file, double min, double max, node_data* point, tree_t* real_expression, tree_t* teylor_expression, tree_t** calc_tree_array)
{
    diff_error_t error_status = OK;

    fprintf(file, "set encoding utf8\n"
                  "set grid\n"
                  "set xrange [%lg : %lg]\n", min, max);

    fprintf(file, "set yrange [");
    error_status = fprintf_tree(file, calc_tree_array[0]);
    if (error_status)
        return error_status;
    fprintf(file, " - 10 :");
    error_status = fprintf_tree(file, calc_tree_array[0]);
    if (error_status)
        return error_status;
    fprintf(file, " + 10]\n");

    tree_t tangent_tree = {};
    error_status = create_tangent_tree(calc_tree_array, &tangent_tree);
    if (error_status)
        return error_status;

    fprintf(file, "plot '-' with lines lw 2 lc rgb 'blue' title 'Основное выражение', "
                  "'-' with lines dt 2 lw 2 lc rgb 'red' title 'Разложенипе по Тейлору',"
                  "'-' with lines lw 2 lc rgb 'green' title 'Касательная'\n");
    tree_t* tree_array[] = {real_expression, teylor_expression, &tangent_tree};

    for (size_t tree = 0; tree < sizeof(tree_array) / sizeof(tree_array[0]); tree++)
    {
        for ((*point).digit = min; (*point).digit < max; (*point).digit += INCREMENT)
        {
            tree_t copied_tree = {};
            error_status = tree_init(&copied_tree);
            if (error_status)
                return error_status;
            copied_tree.tree_root = copy_node(tree_array[tree] -> tree_root);

            error_status = calc_current_node(copied_tree.tree_root);
            if (error_status)
                return error_status;

            fprintf(file, "%lg ", (*point).digit);
            error_status = fprintf_tree(file, &copied_tree);
            if (error_status)
                return error_status;
            fputc('\n', file);

            error_status = tree_destroy(&copied_tree);
            if (error_status)
                return error_status;
        }
        fprintf(file, "e\n");
    }
    fflush(file);

    return error_status;
}

diff_error_t create_tangent_tree(tree_t** tree_array, tree_t* tangent_tree)
{
    diff_error_t error_status = OK;

    tangent_tree -> tree_root = _ADD(tree_array[0] -> tree_root, _MUL(tree_array[1] -> tree_root, _SUB(_VAR(X), _CONST(var_array[0].value.digit))));

    return error_status;
}
