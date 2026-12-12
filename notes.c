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
        the same with parse_args we do here, we create a if condition but here we don't want the argc just we send the other informations 
            what this function do : 
                this function accept three argument one is the string we want to process 
                                                    second the strategy struct by a double pointer 
                                                    third the bench struct.
                    send string that can ft_split accept and store it in a temperary pointer
                    check if the address is null or the first character is null-terminator
                        if that true check if the temp address in NULL because if it is that, that's mean the allocation fails we should free all and stop the program with zero output.
                        return zero we stop that fucking program in the same time.
                    create a while loop that stop in null-terminator.
                        create a if condition that call process_token() and work if it return 0;
                            if own codition work we freing temp.
                            stop and return zero.
                    freing temp.
                    return true.
    creat a if condition and call has_duplicates() and give it a pointer i with own two structs
        what this function do |has_duplicates()|: 
                this funtion recieve a pointer of struct t_node type.
            first declare two structs of t_node (current, runner)
            create a while that turn in owr struct we receive
                give the pointer of the next struct in own stuct to the second variable we declare
                create new while that turn in the second variable we already store.
                    if condition and look to the value of own two struct if it have the same value 
                        we stop own function and return true (1)
                    we go to the next node. 
            return (false); 
            call assign_indices() that receive t_node type and named it stack by pointer like (t_node *stack)
                declare two t_node type by pointer value (current, runner)
                declare one integer named idx;
                
                give the address of stack that our function receive to current
                create a while loop that turn in current while it is valid value
                    give idx zero;
                    give also runner a address of stack.
                    create a while loop that work if runner valid
                        if condition run if runner-> value less than current->value
                            if that true encryment idx;
                        turn runner->next to runner.
                    give idx to current->index = idx;
                    give current->next to current.
            return true
        we return false (0);
*/

/*
    stack_clear():

    this function receive a double pointer of t_node type, and in main we send address of the headstack_a
        declare a t_node pointer (tmp)
        check if the head or the first address is null
            return nothing to stop own function.
        create a while loop that stop if value of address stack is null.
            use swap methoud with store the next in tmp
            and free the node.
            and return tmp to *stack.
        give null to *stack
*/

/*
    compute_discorder():
    introduction: what this function do : this function calculates how discordered a linked list is 
        0.0 = perfectly sorted.
        1.0 = completely reversed (for distinct values).
        0.0~1.0 = partially disordered.
    leets explain the code structure: 
        declare two nodes i and j;by pointers we use it in own double while loop
        declare tow double (mistakes, total_pairs) we use mistakes to count how many fails we have or the total of pairs.

        check if pointer itself is valid (a) or the next node is valid (a->next)
            if is not valid we stop the function and return zero by double. 
        clear own two double variables to a null value with double type.
        give i a address of a to use it in our while loop
        create a while loop that work only if i valid 
            give the next node in i to j
            create another while loop that work if j valide
                add one to total_pairs bcs if the process here that's mean we have another node
                compare between the value of i with j if j less that i that's mean is a mistake
                    add one to mistakes.
                increment j to next
            increment i t next.
        make sure if total_pairs is not zero bcs if it is zero that's mean own loops don't work and we must return zero.
        return mistakes / total_pairs
*/



int	is_sorted(t_node *a)
{
	if (!a)
		return (1);
	while (a->next)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
	}
	return (1);
}

/*
    is_sorted(): 
         what is the role of this function : 
            checks whether stack A is already sorted in ascending order.
                ~ Return true if Stack is sorted.
                ~ Return false if Stack is not sorted.
            Purpose in Push_swap: Avoid unnecessary sorting operations if the stack is laredy sorted.
            
*/