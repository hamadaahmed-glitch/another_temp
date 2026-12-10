#include "push_swap.h"


int main(int ac, char **av){
    t_node *stack_a; // here we create a linked list variable, use to store the stack input.
    t_node *stack_b; // the same but this use just to swap the own old numbers.
    t_bench bench; // store the count of how many variable of each variable we have.

    if(ac >= 2){ // here make sure if the input correct and the use don't just run the program without any other information.
        stack_a = NULL; // pff
        stack_b = NULL; // pff
        bench = (t_bench){0}; // another pff.
        if(!parse_args(ac, av, &stack_a, &bench)){ // here we call the parse function that process own input 
            write(2, "Error\n", 6);
            stack_clear(&stack_a);
            return (1);
        }
        
    }
    return (0);
}