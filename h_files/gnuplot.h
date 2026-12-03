#pragma once

#include "error_codes.h"

diff_error_t plot_polynomial(FILE* file, tree_t* real_expression, tree_t* teylor_expression, tree_t** tree_array);
void determine_x_limits(double* min, double* max, node_data point);
diff_error_t fprintf_plot_inf(FILE* file, double min, double max, node_data* point, tree_t* real_expression, tree_t* teylor_expression, tree_t** tree_array);
diff_error_t create_tangent(node_data point, tree_t* real_expression, tree_t* tangent_tree);
diff_error_t create_tangent_tree(tree_t** tree_array, tree_t* tangent_tree);
