#include "../h_files/diff.h"
#include "../h_files/dump.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"

int main(void)
{
    FILE *tex = fopen("latex.tex", "w");

    node_t * root = get_g("cos(ln(1+ln(x))^2)$");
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
    //printf("%lg = f'(0)\n", eval_equation(first_div, 0));
    teach_me(tex, simplified_root, VAR_X);
    print_html(first_div, FNAME, PIC_NAME);

    tree_dtor(root);
    tree_dtor(first_div);
    tree_dtor(simplified_root);

    fclose(tex);

    return 0;
}