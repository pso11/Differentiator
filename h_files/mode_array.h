#include "count_mode.h"
#include "differentiator.h"
#include "teylor_mode.h"

inline diff_error_t (*mode_array[])(tree_t* tree, FILE* file) =
{
    &calc_expr,
    &differential_mode,
    &teylor_mode
};

