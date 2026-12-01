#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "main.h"
#include "count_mode.h"
#include "get_tree.h"
#include "differentiator.h"
#include "LaTex_tree.h"
#include "mode_array.h"

size_t run_number = 0;

int main(const int argc, const char* argv[])
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    diff_error_t error_status = OK;
    tree_t tree = {};
    DUMP_INIT(tree);

    run_number = define_run_number("run_number.txt");

    size_t chosen_mode = 0;
    while ((chosen_mode = ask_user_mode()) != 4)
    {
        error_status = tree_init(&tree);
        ASSERT(tree, error_status);

        error_status = get_tree(argv[1], &tree);
        ASSERT(tree, error_status);

        error_status = fprintf_tex(&tree, 0);
        ASSERT(tree, error_status);

        error_status = mode_array[chosen_mode - 1](&tree);
        ASSERT(tree, error_status);

        error_status = tree_destroy(&tree);
        ASSERT(tree, error_status);

    }

    error_status = fprintf_tex(&tree, 4);
    ASSERT(tree, error_status);

    return 0;
}
