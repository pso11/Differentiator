#include <TXLib.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>

#include "main.h"
#include "count_mode.h"
#include "get_tree.h"
#include "differentiator.h"
#include "LaTex_tree.h"
#include "mode_array.h"
#include "teylor_mode.h"

size_t run_number = 0;

int main(const int argc, const char* argv[])
{
    // SetConsoleCP(65001);
    // SetConsoleOutputCP(65001);
    setlocale(LC_NUMERIC, "C");

    diff_error_t error_status = OK;
    tree_t tree = {};
    DUMP_INIT(tree);

    error_status = tree_init(&tree);
    ASSERT(tree, error_status);

    error_status = get_tree(argv[1], &tree);
    ASSERT(tree, error_status);

    FILE* file = go_to_tex_folder("run_number.txt");
    if (file == NULL)
    ASSERT(tree, NULL_FILE_POINT);

    error_status = fwrite_tex_intro(file);
    ASSERT(tree, error_status);

    for (size_t i = 0; i < 3; i++)
    {
        error_status = mode_array[i](&tree, file);
        ASSERT(tree, error_status);
    }

    error_status = fprintf_tex_end(file);
    ASSERT(tree, error_status);

    error_status = tree_destroy(&tree);
    ASSERT(tree, error_status);

    return 0;
}
