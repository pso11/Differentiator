
#include "error_codes.h"
struct tree_node_t;
struct tree_t;

diff_error_t get_tree(const char* file_name, tree_t* tree);
char* create_file_buffer(const char* file_name, FILE* file);
size_t define_file_size(const char* file_name);
diff_error_t fill_tree_structure(tree_node_t* current_node, tree_t* tree, const char* tree_buffer, size_t* buffer_position);
int no_or_empty_file_created(const char* file_name);
diff_error_t link_nodes(tree_t* tree, tree_node_t* node_pointer, tree_node_t* current_node);
diff_error_t fill_node(tree_node_t* node_pointer, const char* data_buffer, size_t* buffer_position);
diff_error_t create_one_node(tree_node_t* node_to_create, const char* data_buffer, size_t* buffer_position, tree_t* tree, tree_node_t* current_node);

const int MAX_DATA_LEN = 10;
