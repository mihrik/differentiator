#ifndef SPECIAL_TYPES_H
#define SPECIAL_TYPES_H

typedef enum error_codes
{
    SUCCESSFUL_RETURN       = 1,
    WRONG_INPUT             = 10,
    NULL_ROOT_MEANING       = 11,
    MEMORY_ALLOCATION_ERROR = 12,
    WRONG_TREE_STRUCTURE    = 13,
    UNAVAILABLE_FILE        = 14,
    NO_NUMBER_FOUND         = 15,
    NO_OPERATION_FOUND      = 16,
    NO_VARIABLE_FOUND       = 17
} error_codes;

typedef enum arithmetic_op
{
    ADD    = 1,
    SUB    = 2,
    MUL    = 3,
    DIV    = 4,
    EXP    = 5,
    LOG    = 6,
    COS    = 7,
    SIN    = 8,
    TAN    = 9,
    COT    = 10,
    ARCSIN = 11,
    ARCCOS = 12,
    ARCTAN = 13,
    ARCCOT = 14,
    TH     = 15,
    CTH    = 16,
    SH     = 17,
    CH     = 18,
    LN     = 19,
    UKS = 666
} arithmetic_op;

typedef struct tasks
{
    char *equation;
    double taylor_dot;
    double scale;
    int taylor_lim;
} tasks;

typedef enum variable
{
    VAR_X = 1,
    VAR_Y = 2,
    VAR_Z = 3,
    UKV   = 4
} variable;

typedef enum type_t
{
    NUM = 1,
    VAR = 2,
    OP  = 3,
    SST = 4
} type_t;

typedef union val_type
{
    double number;
    arithmetic_op op;
    variable var;
    int sub;
} val_type;

typedef struct node_t
{
    type_t type;
    val_type value;
    node_t *left_child;
    node_t *right_child;
    node_t *parent;
} node_t;

#endif