/*
first what is push swap: 
    push swap is a C program that takes multiple integers as arguments and sorts them in ascending order
        using two stacks and a limited set of instructions.

what is stack: stack is a data structure that follows the LIFO principle 
like : 
#include <stdio.h>

int main(void)
{
    int stack[3];
    int top = -1;

    stack[++top] = 10;
    stack[++top] = 20;
    stack[++top] = 30;
    
    while(top >= 0)
        printf("%d\n", stack[top--]);
    
    return (0);
}

*/


/*
    here we explain to this 
int	main(int argc, char **argv)
{
	t_node	*stack_a;
	t_node	*stack_b;
	t_bench	bench;

	if (argc < 2)
		return (0);
	stack_a = NULL;
	stack_b = NULL;
	bench = (t_bench){0};
	if (!parse_args(argc, argv, &stack_a, &bench));
}
    first in own prototype we just use a argc argv method 
        we declare two sacks (a and b)
        we declare a another struct that store own informations
        
        okey and do not forget that we work in argc argv method that's mean 
            is important to check the length of arguments if we have a number less that 
            two we stop the process and return zero.
        we clear own three structs we already declare.
        we create an if condition and in the same time we call another function
            that process and parse own input and if we have any error the function return 0
            that why we do an if condition with antonym of what the function return.
        and if the function return zero that we reverse zero the 1 to run that : 
            {
		        write(2, "Error\n", 6);
		        stack_clear(&stack_a);
		        return (1);
	        }
        just we print a error message and clear ows last stack.
*/


/*
    now we search for what this function do : parse_args(argc, argv, &stack_a, &bench)
    first this function accept four arguments: own argc and argv
                                                own two structs
    we declare one only variable that use in own while to send string by string to another function
    creat a while that stop if it in the last argument. 
        the same with parse_args we do here we create a if condition but here we don't want the argc just we send the other informations 
            what this function do : 
                this function accept three argument one is the string we want to process 
                                                    second the strategy struct by a double pointer 
                                                    third the bench struct.
                    send the sting it accept to ft_split and store it i a temp pointer
                    check if the address is null or the first character is null-terminator
                        if that true check if the temp address in NULL because if it is that, that's mean the allocation fails we should free all and stop the program with zero output.
            if the function fails it return zero we stop that fucking program in the same time.
    
    
*/