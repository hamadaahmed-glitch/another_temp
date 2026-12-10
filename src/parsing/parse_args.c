#include "push_swap.h"

static int process_arg(char *arg, t_node **a, t_bench *bench)
{
    char **temp;
    int j;

    temp = ft_split(arg, ' ');
    if(!temp || !*temp){
        if(temp)
            free_split(temp);
    }
}


int parse_args(int ac, char **av, t_node **a, t_bench *bench){// this function is : 
    int i;

    i = 1;
    while(i < ac){ // here we create an while loop that give string by string
        if(!process_arg(av[i], a, bench))// to this function 
            return (0);// and if we have any error we stop the origin function and return 0.
        i++;
    }
}
