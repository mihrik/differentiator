#include "../h_files/dump.h"
#include "../h_files/colors.h"
#include "../h_files/tree.h"

static const int MAX_OPERATION_NAME_LEN = 10;

typedef struct operation
{
    const char name[MAX_OPERATION_NAME_LEN];
    arithmetic_op op;
    void (*latex_f)(FILE *tex, node_t *root);
    bool met_in_equation;
} operation;

static operation operations[] =
{
    {.name = "add"   , .op = ADD   , .latex_f = add_latex_dump   , .met_in_equation = false},
    {.name = "sub"   , .op = SUB   , .latex_f = sub_latex_dump   , .met_in_equation = false},
    {.name = "mul"   , .op = MUL   , .latex_f = mul_latex_dump   , .met_in_equation = false},
    {.name = "div"   , .op = DIV   , .latex_f = div_latex_dump   , .met_in_equation = false},
    {.name = "exp"   , .op = EXP   , .latex_f = exp_latex_dump   , .met_in_equation = false},
    {.name = "log"   , .op = LOG   , .latex_f = log_latex_dump   , .met_in_equation = false},
    {.name = "cos"   , .op = COS   , .latex_f = cos_latex_dump   , .met_in_equation = false},
    {.name = "sin"   , .op = SIN   , .latex_f = sin_latex_dump   , .met_in_equation = false},
    {.name = "tan"   , .op = TAN   , .latex_f = tan_latex_dump   , .met_in_equation = false},
    {.name = "cot"   , .op = COT   , .latex_f = cot_latex_dump   , .met_in_equation = false},
    {.name = "arcsin", .op = ARCSIN, .latex_f = arcsin_latex_dump, .met_in_equation = false},
    {.name = "arccos", .op = ARCCOS, .latex_f = arccos_latex_dump, .met_in_equation = false},
    {.name = "arctan", .op = ARCTAN, .latex_f = arctan_latex_dump, .met_in_equation = false},
    {.name = "arccot", .op = ARCCOT, .latex_f = arccot_latex_dump, .met_in_equation = false},
    {.name = "th"    , .op = TH    , .latex_f = th_latex_dump    , .met_in_equation = false},
    {.name = "cth"   , .op = CTH   , .latex_f = cth_latex_dump   , .met_in_equation = false},
    {.name = "sh"    , .op = SH    , .latex_f = sh_latex_dump    , .met_in_equation = false},
    {.name = "ch"    , .op = CH    , .latex_f = ch_latex_dump    , .met_in_equation = false}
};

static int pic_num = 0;
static int node_num = 0;
static int operation_num = 1;

error_codes print_spears(node_t *root, FILE *png)
{
    node_num++;

    if (node_num != 0)
    {
        fprintf(png, "node%d [color=\"BLACK\", penwidth=1];\n", node_num);
    }

    int cur_node = node_num;

    dump_val(png, root);

    if (root->left_child)
    {
        fprintf(png, "node%d -> ", cur_node);
        print_spears(root->left_child, png);
    }
    if (!is_unary(root))
    {
        if (root->right_child)
        {
            fprintf(png, "node%d -> ", cur_node);
            print_spears(root->right_child, png);
        }
    }

    return SUCCESSFUL_RETURN;
}

error_codes prepare_png(node_t *root, const char fname[])
{

    FILE *png = fopen(fname, "w+");

    if (png == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "UNAVAILABLE FILE: <%s>, while doing prepare_png\n", fname);
        return UNAVAILABLE_FILE;
    }

    fprintf(png, "digraph {\n\n");
    fprintf(png, "splines=line;\n");

    node_num = 0;
    print_spears(root, png);

    fprintf(png, "}\n");

    fclose(png);

    return SUCCESSFUL_RETURN;
}

error_codes print_html(node_t *root, const char fname[], const char pic_name[])
{
    FILE *png = NULL;
    if (pic_num == 0)
        png = fopen(fname, "w");
    else
        png = fopen(fname, "a");

    if (png == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "UNAVAILABLE FILE: <%s>, while doing prepare_png\n", fname);
        return UNAVAILABLE_FILE;
    }

    pic_num++;

    char pic_file_name[MAX_FILE_NAME_LEN] = {};
    sprintf(pic_file_name, "txt_files/%s%d.txt", pic_name, pic_num);

    char png_file_name[MAX_FILE_NAME_LEN] = {};
    sprintf(png_file_name, "png_files/%s%d.png", pic_name, pic_num);


    prepare_png(root, pic_file_name);
    char system_command[MAX_COMMAND_NAME_LEN] = {};
    sprintf(system_command, "dot %s -Tpng -o %s", pic_file_name, png_file_name);
    system(system_command);

    fprintf(png, "<img src=%s width=1200px>\n", png_file_name);

    fclose(png);

    return SUCCESSFUL_RETURN;
}

void dump_num(FILE *png, node_t *root)
{
    fprintf(png, "node%d [shape=box; style = filled; fillcolor = \"#6224c7\"; color = \"#000000\";\n", node_num);
    fprintf(png, "  label = \"%lg\"; ]\n\n", root->value.number);
}

#define PRINT_VAR_NODE_(x) {\
    fprintf(png, "node%d [shape=triangle; style = filled; fillcolor = \"#27d921\"; color = \"#000000\";\n", node_num);\
    fprintf(png, "  label = \"%s\"; ]\n\n", #x);\
}

void dump_var(FILE *png, node_t *root)
{
    switch (root->value.var)
    {
        case VAR_X:
                    {
                        PRINT_VAR_NODE_(X);

                        break;
                    }
        case VAR_Y:
                    {
                        PRINT_VAR_NODE_(Y);

                        break;
                    }
        case VAR_Z:
                    {
                        PRINT_VAR_NODE_(Z);

                        break;
                    }
        case UKV  :
                    {
                        break;
                    }
    }
}

#undef PRINT_VAR_NODE

void dump_op(FILE *png, node_t *root)
{
    fprintf(png, "node%d [shape=circle; style = filled; fillcolor = \"#bdc951\"; color = \"#000000\";\n", node_num);\
    fprintf(png, "  label = \"%s\"; ]\n\n", operations[root->value.op - 1].name);\
}


void dump_val(FILE *png, node_t *root)
{
    switch (root->type)
    {
        case NUM:
                 {
                    dump_num(png, root);

                    break;
                 }
        case VAR:
                 {
                    dump_var(png, root);

                    break;
                 }
        case OP :
                 {
                    dump_op(png, root);

                    break;
                 }
    }
}

void latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "$");

    tex_dump_type(tex, root);

    fprintf(tex, "$\n");
}

void tex_dump_type(FILE *tex, node_t *root)
{
    switch (root->type)
    {
        case NUM:
        {
            if (root->value.number < -EPSILON)
            {
                fprintf(tex, "(%lg)", root->value.number);

                break;
            }
            fprintf(tex, "{%lg}", root->value.number);

            break;
        }
        case VAR:
        {
            var_latex_dump(tex, root);

            break;
        }
        case OP:
        {
            op_latex_dump(tex, root);
        }
    }
}

void sub_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, "-");
    tex_dump_type(tex, root->right_child);
    fprintf(tex, ")");
    operations[SUB - 1].met_in_equation = true;
}

void add_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, "+");
    tex_dump_type(tex, root->right_child);
    fprintf(tex, ")");
    operations[ADD - 1].met_in_equation = true;
}

void mul_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "{");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, "\\cdot");
    tex_dump_type(tex, root->right_child);
    fprintf(tex, "}");
    operations[MUL - 1].met_in_equation = true;
}

void div_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\frac");
    fprintf(tex, "{");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, "}{");
    tex_dump_type(tex, root->right_child);
    fprintf(tex, "}");
    operations[DIV - 1].met_in_equation = true;
}

void exp_latex_dump(FILE *tex, node_t *root)
{
    if (root->left_child->type == NUM && is_zero(root->left_child->value.number - exp(1)))
    {
        fprintf(tex, "e^");
    }
    else
    {
        fprintf(tex, "(");
        tex_dump_type(tex, root->left_child);
        fprintf(tex, ")^");
    }

    if (root->right_child->type == NUM && is_zero(root->right_child->value.number - exp(1)))
    {
        fprintf(tex, "{e}");
    }
    else
    {
        fprintf(tex, "{");
        tex_dump_type(tex, root->right_child);
        fprintf(tex, "}");
    }
    operations[EXP - 1].met_in_equation = true;
}

void cos_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\cos(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[COS - 1].met_in_equation = true;
}

void sin_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\sin(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[SIN - 1].met_in_equation = true;
}

void tan_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\tan(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[TAN - 1].met_in_equation = true;
}

void cot_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\cot(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[COT - 1].met_in_equation = true;
}

void arccos_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\cos^{-1}(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[ARCCOS - 1].met_in_equation = true;
}

void arcsin_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\sin^{-1}(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[ARCSIN - 1].met_in_equation = true;
}

void arctan_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\tan^{-1}(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[ARCTAN - 1].met_in_equation = true;
}

void arccot_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\cot^{-1}(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[ARCCOT - 1].met_in_equation = true;
}

void ch_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\cosh(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[CH - 1].met_in_equation = true;
}

void sh_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\sinh(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[SH - 1].met_in_equation = true;
}

void th_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\tanh(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[TH - 1].met_in_equation = true;
}

void cth_latex_dump(FILE *tex, node_t *root)
{
    fprintf(tex, "\\coth(");
    tex_dump_type(tex, root->left_child);
    fprintf(tex, ")");
    operations[CTH - 1].met_in_equation = true;
}

void log_latex_dump(FILE *tex, node_t *root)
{
    if (root->left_child->type == NUM && is_zero(root->left_child->value.number - exp(1)))
    {
        fprintf(tex, "\\ln(");

    }
    else
    {
        fprintf(tex, "\\log");
        fprintf(tex, "_{");
        tex_dump_type(tex, root->left_child);
        fprintf(tex, "}(");
    }

    if (root->right_child->type == NUM && is_zero(root->right_child->value.number - exp(1)))
    {
        fprintf(tex, "e)");
    }
    else
    {
        tex_dump_type(tex, root->right_child);
        fprintf(tex, ")");
    }
}

void teach_me(FILE *tex, node_t *root, variable var)
{
    fprintf(tex, "\\textbf{\\S13. Производная. Дифференциал функции.}\\\\\\\\");
    fprintf(tex, "\\emph{Правила нахождения производных элементарных функций:}\\\\\\\\");
    fprintf(tex, "$");
    print_rules(tex);
    fprintf(tex, "$");
    fprintf(tex, "\\\\\\\\");
    fprintf(tex, "\\textsf{Задачи}\\\\");
    fprintf(tex, "1. Найти производную функции y = f(x), если:\\\\");
    fprintf(tex, "y = ");
    fprintf(tex, "$");
    op_latex_dump(tex, root);
    fprintf(tex, "$");
    fprintf(tex, "\\\\\\\\");
    fprintf(tex, "Решение:\\\\\\\\");
    fprintf(tex, "$");
    mathematical_analysis(tex, root, var);
    fprintf(tex, "$");
}

void mathematical_analysis(FILE *tex, node_t *root, variable var)
{
    if (root == NULL || root->type == NUM || root->type == VAR)
        return;

    bool err = false;
    node_t *derivative = find_derivative(root, &err, var);

    fprintf(tex, "%d) (", operation_num++);
    op_latex_dump(tex, root);
    fprintf(tex, ")' = ");
    op_latex_dump(tex, derivative);
    tree_dtor(derivative);
    fprintf(tex, "\\\\");
    mathematical_analysis(tex, root->left_child, var);
    mathematical_analysis(tex, root->right_child, var);
}

void op_latex_dump(FILE *tex, node_t *root)
{
    if (root->left_child == NULL)
    {
        fprintf(tex, "%g\\\\", eval_equation(root, 1));

        return;
    }

    operations[root->value.op - 1].latex_f(tex, root);
}

void var_latex_dump(FILE *tex, node_t *root)
{
    switch (root->value.var)
    {
        case VAR_X: fprintf(tex, "{%c}", 'x'); break;
        case VAR_Y: fprintf(tex, "{%c}", 'y'); break;
        case VAR_Z: fprintf(tex, "{%c}", 'z'); break;
        case UKV  : break;
    }
}

void constant_rule(FILE *tex)
{
    fprintf(tex, "c' = 0, c = const\\\\");
}

void powerful_rule(FILE *tex)
{
    fprintf(tex, "(x^{a})' = a x^{a - 1}\\\\");
}

void exponential_rule(FILE *tex)
{
    fprintf(tex, "(a^{x})' = a^{x} \\ln{a}\\\\");
    fprintf(tex, "(e^{x})' = e^{x}\\\\");
}

void logarithmic_rule(FILE *tex)
{
    fprintf(tex, "(\\log_{a}{x})' = \\frac{1}{\\ln{a} x}\\\\");
    fprintf(tex, "(\\ln{x})' = \\frac{1}{x}\\\\");
}

void trig_rule(FILE *tex)
{
    fprintf(tex, "(\\sin(x))' = \\cos(x)\\\\");
    fprintf(tex, "(\\cos(x))' = -\\sin(x)\\\\");
    fprintf(tex, "(\\tan(x))' = \\frac{1}{{(\\cos(x))^2}}\\\\");
    fprintf(tex, "(\\cot(x))' = -\\frac{1}{{(\\sin(x))^2}}\\\\");
}

void arc_rule(FILE *tex)
{
    fprintf(tex, "(\\arcsin(x))' = \\frac{1}{\\sqrt(1 - x^2)}\\\\");
    fprintf(tex, "(\\arccos(x))' = -\\frac{1}{\\sqrt(1 - x^2)}\\\\");
    fprintf(tex, "(\\tan(x)^{-1})' = \\frac{1}{1 + x^2}\\\\");
    fprintf(tex, "(\\cot(x)^{-1})' = -\\frac{1}{1 + x^2}\\\\");
}

void hyperbolic_rule(FILE *tex)
{
    fprintf(tex, "(\\sinh(x))' = \\cosh(x)\\\\");
    fprintf(tex, "(\\cosh(x))' = \\sinh(x)\\\\");
    fprintf(tex, "(\\tanh(x))' = \\frac{1}{{(\\cosh(x))^2}}\\\\");
    fprintf(tex, "(\\coth(x))' = -\\frac{1}{{(\\sinh(x))^2}}\\\\");
}

void arithmetic_rule(FILE *tex)
{
    fprintf(tex, "(f(x) + g(x))' = f'(x) + g'(x)\\\\");
    fprintf(tex, "(f(x) - g(x))' = f'(x) - g'(x)\\\\");
    fprintf(tex, "(f(x) \\cdot g(x))' = f'(x) \\cdot g(x) + f(x) \\cdot g'(x)\\\\");
    fprintf(tex, "(\\frac{f(x)}{g(x)})' = \\frac{f'(x) \\cdot g(x) - f(x) \\cdot g'(x)}{(g(x))^2}\\\\");
}

void print_rules(FILE *tex)
{
    arithmetic_rule(tex);
    hyperbolic_rule(tex);
    arc_rule(tex);
    trig_rule(tex);
    logarithmic_rule(tex);
    exponential_rule(tex);
    powerful_rule(tex);
    constant_rule(tex);
}