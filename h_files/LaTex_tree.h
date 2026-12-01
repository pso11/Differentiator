diff_error_t fprintf_tex(tree_t* tree, size_t mode);
diff_error_t fwrite_tex_intro(FILE* file);
diff_error_t fwrite_tex_end(FILE* file);
diff_error_t fprintf_tree(FILE* file, tree_t* tree);
diff_error_t fprintf_current_node(FILE* file, tree_node_t* current_node);
diff_error_t fprintf_mode_inf(FILE* file, tree_t* tree, size_t mode);
