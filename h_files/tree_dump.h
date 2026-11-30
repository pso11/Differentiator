#pragma once

diff_error_t tree_dump(tree_t* tree);
void fwrite_txt_dump(const tree_t* tree, FILE* file);
void fwrite_html_dump(const tree_t* tree, FILE* html_file, const char* img_file_name);
void fwrite_stars(size_t number, FILE* file);
void fprintf_beautiful(FILE* file_name, const char* string);
void fprintf_error_inf(const tree_t* tree, FILE* file);
void fprintf_tree_data(const tree_t* tree, FILE* file);
diff_error_t node_veryficator(tree_node_t* current_node, int* visited_nodes, tree_t* tree);
diff_error_t tree_veryficator(tree_t* tree);
diff_error_t fwrite_graph_dump(const tree_t* tree);
void fprintf_nodes(FILE* file, size_t* visited_nodes, tree_node_t* current_node, const tree_t* tree);
void fprintf_edge(FILE* file, tree_node_t* current_node, tree_node_t* linked_node,
                      const char* line_status, const char* edge_color, double penwidth);
void fprintf_node(FILE* file, tree_node_t* current_node, const char* label_color,
                  const char* stroke_color, double penwidth);
void fprintf_invis_edges(FILE* file, const tree_t* tree, tree_node_t* current_node, size_t* depth);
char* define_file(size_t log_number, const char* main_folder_name, const char* folder_name);

constexpr int MAX_PATH_LEN = 100;
