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
    {"tan", TAN},
    {"sin", SIN},
    {"ctan", CTAN},
    {"sinh", SINH},
    {"cosh", COSH},
    {"tanh", TANH},
    {"ctanh", CTANH},
    {"log", LOG},
    {"ln", LN},
    {"exp", EXP}
};
