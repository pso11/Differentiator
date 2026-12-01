#pragma once

struct var_def
{
    const char* data;
    var_type_e code;
};

struct op_def
{
    const char* data;
    op_type_e code;
};


inline const var_def var_array[] =
{
    {"x", X},
    {"y", Y},
    {"z", Z}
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
