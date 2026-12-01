#ifndef DUMP_H
#define DUMP_H
#include "diff.h"

const char * const PIC_NAME = "MEOW";
const char * const FNAME = "LOGFILE.html";
const int MAX_FILE_NAME_LEN = 40;
const int MAX_COMMAND_NAME_LEN = 120;
const int MAX_OUTPUT_LEN = 500;

error_codes prepare_png(node_t *root, const char fname[]);
error_codes print_html(node_t *root, const char fname[], const char pic_name[]);
error_codes print_spears(node_t *root, FILE *png);
void dump_num(FILE *png, node_t *root);
void dump_var(FILE *png, node_t *root);
void dump_op(FILE *png, node_t *root);
void dump_val(FILE *png, node_t *root);
void tex_dump_type(FILE *tex, node_t *root);
void latex_dump(FILE *tex, node_t *root);
void sub_latex_dump(FILE *tex, node_t *root);
void add_latex_dump(FILE *tex, node_t *root);
void mul_latex_dump(FILE *tex, node_t *root);
void div_latex_dump(FILE *tex, node_t *root);
void op_latex_dump(FILE *tex, node_t *root);
void var_latex_dump(FILE *tex, node_t *root);
void exp_latex_dump(FILE *tex, node_t *root);
void log_latex_dump(FILE *tex, node_t *root);
void cot_latex_dump(FILE *tex, node_t *root);
void tan_latex_dump(FILE *tex, node_t *root);
void cos_latex_dump(FILE *tex, node_t *root);
void sin_latex_dump(FILE *tex, node_t *root);
void arccot_latex_dump(FILE *tex, node_t *root);
void arctan_latex_dump(FILE *tex, node_t *root);
void arccos_latex_dump(FILE *tex, node_t *root);
void arcsin_latex_dump(FILE *tex, node_t *root);
void ch_latex_dump(FILE *tex, node_t *root);
void th_latex_dump(FILE *tex, node_t *root);
void cth_latex_dump(FILE *tex, node_t *root);
void sh_latex_dump(FILE *tex, node_t *root);
void mathematical_analysis(FILE *tex, node_t *root, variable var);
void teach_me(FILE *tex, node_t *root, variable var);
void constant_rule(FILE *tex);
void powerful_rule(FILE *tex);
void exponential_rule(FILE *tex);
void logarithmic_rule(FILE *tex);
void trig_rule(FILE *tex);
void arc_rule(FILE *tex);
void hyperbolic_rule(FILE *tex);
void arithmetic_rule(FILE *tex);
void print_rules(FILE *tex);

#endif