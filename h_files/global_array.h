#pragma once

struct var_def
{
    const char* data;
    var_type_e code;
    node_data value;
};

struct op_def
{
    const char* data;
    op_type_e code;
};


inline var_def var_array[] =
{
    {"x", X, {.digit = POISON}},
    {"y", Y, {.digit = POISON}},
    {"z", Z, {.digit = POISON}}
};

inline const op_def op_array[] =
{
    {"+", ADD},
    {"-", SUB},
    {"/", DIV},
    {"*", MUL},
    {"^", POW},
    {"cos", COS},
    {"tg", TAN},
    {"sin", SIN},
    {"ctg", CTAN},
    {"sinh", SINH},
    {"cosh", COSH},
    {"tgh", TANH},
    {"ctgh", CTANH},
    {"log", LOG},
    {"ln", LN},
    {"exp", EXP}
};


