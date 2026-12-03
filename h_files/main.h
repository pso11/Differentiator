#ifdef TREE_USE_INT
    typedef int tree_elem_t;
    #define TREE_SPECIFICATOR "d"
    const tree_elem_t POISON = 10928;
    #define CHECK_POISON(argument) argument == POISON
    #define CHECK_EQUAL(var_1, var_2) var_1 == var_2

#elif defined(TREE_USE_DOUBLE)
    typedef double tree_elem_t;
    #define TREE_SPECIFICATOR "lg"
    #include <math.h>
    const tree_elem_t POISON = NAN;
    int compare_doubles(double var1, double var2);
    #define CHECK_POISON(argument) isnan(argument)
    #define CHECK_EQUAL(var_1, var_2)compare_doubles(var_1, var_2)
#else
    #error "Error: Neither TREE_USE_INT nor TREE_USE_DOUBLE is defined!"
#endif

#include "error_codes.h"
#include "nodes_type.h"

union node_data
{
    double digit;
    var_type_e var;
    op_type_e op;
};

struct tree_node_t
{
    node_data data;
    tree_node_t* left_node;
    tree_node_t* right_node;
    tree_node_t* parent_node;
    node_type_e type;
};

struct tree_t
{
    #ifdef TREE_DEBUG
        size_t line;
        const char* file;
        const char* call_file;
        size_t call_line;
        const char* function;
        const char* birth_function;
        const char* val_name;
        diff_error_t error_code;
        char* log_dir_path;
        size_t dump_num;
    #endif

    tree_node_t* tree_root;
};

#ifdef TREE_DEBUG
    #include "error_codes.h"
    #include "tree_dump.h"

    #define FILL_DBG(error)                \
        tree -> line       = __LINE__ ;    \
        tree -> file       = __FILE__;     \
        tree -> function   = __FUNCTION__;

    #define TREE_VERYFICATION(tree)            \
        error_status = tree_veryficator(tree); \
        if (error_status)                      \
        {                                      \
            FILL_DBG(error_status);            \
            return error_status;               \
        }

    #define ASSERT(tree, error_status)          \
            if (error_status)                   \
            {                                   \
                tree.error_code = error_status; \
                tree.call_file = __FILE__ ;     \
                tree.call_line = __LINE__;      \
                tree_dump(&tree);               \
                tree_destroy(&tree);            \
                return -1;                       \
            }
    #define DUMP_INIT(tree)                     \
            tree.val_name = #tree;              \
            tree.birth_function = __FUNCTION__; \

    #define DEFINE_LOG_FILE(argument) define_log_file(argument)
#else
    #define FILL_DBG(error)             ;
    #define tree_VERYFICATION(tree)     ;
    #define ASSERT(tree, error_status)  ;
    #define DEFINE_LOG_FILE()           ;
    #define DUMP_INIT(tree)             ;
#endif

diff_error_t tree_init(tree_t* tree);
diff_error_t tree_destroy(tree_t* tree);
diff_error_t tree_delete_all_nodes(tree_node_t* current_node);
FILE* go_to_tex_folder(const char* file_name);
void define_folder(size_t log_number);
size_t define_run_number(const char* file_name);
