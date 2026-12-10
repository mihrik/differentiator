#include "../h_files/diff.h"
#include "../h_files/dump.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"

int main(void)
{
    FILE *tex = fopen(LATEX_NAME, "w");
    FILE *gnu = fopen(GNU_NAME, "w");

    node_t * root = get_tree("arctan((((x^3-x^2)/(x-2))^0.5)*(x^3-7*x+6))$");
    bool error = false;

    node_t *simplified_root = copy_node(root, NULL);
    simplifier(&simplified_root, &error);
    if (error)
    {
        tree_dtor(root);
        fclose(tex);
        tree_dtor(simplified_root);

        return 0;
    }


    print_html(simplified_root, FNAME, PIC_NAME);

    node_t *first_div = find_derivative(simplified_root, &error, VAR_X);
    if (error)
    {
        tree_dtor(first_div);
        tree_dtor(root);
        fclose(tex);
        tree_dtor(simplified_root);

        return 0;
    }

    draw_graph(simplified_root, gnu);
    teach_me(tex, simplified_root, VAR_X);
    system("pdflatex -file-line-error -halt-on-error latex.tex");
    print_html(first_div, FNAME, PIC_NAME);

    tree_dtor(root);
    tree_dtor(first_div);
    tree_dtor(simplified_root);

    return 0;
}