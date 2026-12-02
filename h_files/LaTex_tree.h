diff_error_t fprintf_tex(tree_t* tree, const char* mode_message);
diff_error_t fwrite_tex_intro(FILE* file);
diff_error_t fprintf_tree(FILE* file, tree_t* tree);
diff_error_t fprintf_current_node(FILE* file, tree_node_t* current_node);
diff_error_t fprintf_count_intro_tex(tree_t* tree);
diff_error_t fprintf_count_result_tex(tree_t* tree);
diff_error_t fprintf_tex_end(tree_t* tree);
diff_error_t open_tex_file(size_t run_number);
diff_error_t fprintf_diff_intro(tree_t* tree);
diff_error_t fprintf_diff_end(tree_t* tree, size_t derivative_number);
diff_error_t fprintf_teylor_intro(tree_t* tree);

diff_error_t fwrite_teylor_expansion(tree_t** tree_array, int expansion_order);
size_t factorial(size_t number);
