#ifndef DUMP_H
#define DUMP_H
#include "diff.h"

const char * const PIC_NAME = "MEOW";
const char * const FNAME = "LOGFILE.html";
const char * const GNU_NAME = "GNU.gp";
const char * const LATEX_NAME = "latex.tex";
const int MAX_FILE_NAME_LEN = 40;
const int MAX_COMMAND_NAME_LEN = 120;
const int MAX_OUTPUT_LEN = 500;
const int DELTA = 4;
const double SPECIAL_SAMPLE = 0.4;
const int TAYLOR_LIMIT = 4;
const int ENG_ALPHABET_POWER = 26;
const int SUBSTITUTION_REASON = 8;

error_codes prepare_png(node_t *root, const char fname[]);
error_codes print_html(node_t *root, const char fname[], const char pic_name[]);
error_codes print_spears(node_t *root, FILE *png);
void dump_num(FILE *png, node_t *root);
void dump_var(FILE *png, node_t *root);
void dump_op(FILE *png, node_t *root);
void dump_val(FILE *png, node_t *root);
void tex_dump_type(FILE *tex, node_t **root);
void latex_dump(FILE *tex, node_t *root);
void sub_latex_dump(FILE *tex, node_t **root);
void add_latex_dump(FILE *tex, node_t **root);
void mul_latex_dump(FILE *tex, node_t **root);
void div_latex_dump(FILE *tex, node_t **root);
void op_latex_dump(FILE *tex, node_t **root);
void var_latex_dump(FILE *tex, node_t **root);
void exp_latex_dump(FILE *tex, node_t **root);
void log_latex_dump(FILE *tex, node_t **root);
void cot_latex_dump(FILE *tex, node_t **root);
void tan_latex_dump(FILE *tex, node_t **root);
void cos_latex_dump(FILE *tex, node_t **root);
void sin_latex_dump(FILE *tex, node_t **root);
void arccot_latex_dump(FILE *tex, node_t **root);
void arctan_latex_dump(FILE *tex, node_t **root);
void arccos_latex_dump(FILE *tex, node_t **root);
void arcsin_latex_dump(FILE *tex, node_t **root);
void ch_latex_dump(FILE *tex, node_t **root);
void th_latex_dump(FILE *tex, node_t **root);
void cth_latex_dump(FILE *tex, node_t **root);
void sh_latex_dump(FILE *tex, node_t **root);
void mathematical_analysis(FILE *tex, node_t **root, variable var);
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
void gnu_graphics(node_t *node, FILE *gnu);
void draw_graph(node_t *node, FILE *gnu);
void print_instructions(FILE *tex);
void first_question(FILE *tex, node_t *root, variable var);
void second_question(FILE *tex, node_t *root);
void third_question(FILE *tex, node_t *root);
void include_graphic_latex(FILE *tex);
int find_free_sub(void);
void latex_dump_substitutions(FILE *tex);
void sst_latex_dump(FILE *tex, node_t **root);
void do_substitutions(node_t **root, bool allow);
void tex_dump_sub(FILE *tex, node_t *root);
void clear_substitutions(void);
void num_gnu_graphics(node_t *node, FILE* gnu);
void var_gnu_graphics(node_t *node, FILE* gnu);
void gnu_log_graphics(node_t *node, FILE *gnu);
void op_gnu_graphics(node_t *node, FILE *gnu);

#endif