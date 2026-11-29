#ifndef TREE_H
#define TREE_H

#include "special_types.h"
#include <stdio.h>

bool is_arsign(int sign);
bool is_complex_op(char user_input[]);
arithmetic_op get_op(int op);
arithmetic_op get_complex_op(char user_input[]);
bool is_variable(int var);
variable get_var(int var);
node_t * node_ctor(double value, type_t type, node_t *left_child, node_t *right_child);
error_codes read_equation(FILE *fp, node_t *node, node_t *prev_node);
error_codes node_dtor(node_t **node);
error_codes tree_dtor(node_t *root);
error_codes number_analysis(char user_input[], node_t *node);
error_codes operation_analysis(char user_input[], node_t *node);
error_codes variable_analysis(char user_input[], node_t *node);
error_codes value_analysis(char user_input[], node_t *node);
error_codes nodes_checking(node_t *node, FILE *fp);
node_t *copy_node(const node_t *node, node_t *parent);
void set_parent(node_t *root);
bool is_num(node_t *node);
bool is_op(node_t *node);
bool is_unary(node_t *node);
bool node_is_number(node_t *node, double num);

#endif