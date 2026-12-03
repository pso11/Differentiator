#pragma once

#include "error_codes.h"

diff_error_t teylor_mode(tree_t* tree, FILE* file);
diff_error_t destroy_tree_array(tree_t** tree_array, tree_t* tree);
diff_error_t calc_derivative(FILE* file, tree_t** tree_array);
tree_node_t* connect_tree_array(tree_t** tree_array, size_t node_num);
diff_error_t create_teylor_tree(tree_t** tree_array, tree_t* teylor_tree);
diff_error_t fprintf_graphics(FILE* file, tree_t* tree, tree_t* teylor_tree, tree_t** tree_array);
