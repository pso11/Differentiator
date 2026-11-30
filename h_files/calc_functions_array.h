#pragma once

inline tree_elem_t (*function_array[])(tree_elem_t operand_1, tree_elem_t operand_2) =
{
    &tree_add,
    &tree_subt,
    &tree_div,
    &tree_mult,
    &tree_pow,
    &tree_cos,
    &tree_tan,
    &tree_sin,
    &tree_ctan,
    &tree_sinh,
    &tree_cosh,
    &tree_tanh,
    &tree_ctanh,
    &tree_log,
    &tree_ln,
    &tree_exp
};
