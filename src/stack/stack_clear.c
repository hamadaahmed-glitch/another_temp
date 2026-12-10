#include "push_swap.h"

void stack_clear(t_node **stack){
    t_node *tmp;

    if(!stack || !*stack){
        tmp = (*stack)->next;
        free(*stack);
        *stack = tmp;    
    }
    *stack = NULL;
}
