#include <stdio.h>
#include <stdlib.h>

#include "main.h"
#include "count_mode.h"
#include "get_tree.h"
#include "differentiator.h"
#include "LaTex_tree.h"

size_t run_number = 0;

int main(const int argc, const char* argv[])
{
    diff_error_t error_status = OK;
    tree_t tree = {};
    DUMP_INIT(tree);
    run_number = define_run_number("run_number.txt");

    error_status = tree_init(&tree);
    ASSERT(tree, error_status);

    error_status = get_tree(argv[1], &tree);
    ASSERT(tree, error_status);

    // error_status = calc_expr(&tree);
    // ASSERT(tree, error_status);

    tree_dump(&tree);

    error_status = differential_mode(&tree);
    ASSERT(tree, error_status);

    error_status = tree_destroy(&tree);
    ASSERT(tree, error_status);

    return 0;
}
