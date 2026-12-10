#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <unistd.h>
#include <stdlib.h>

typedef struct s_node {
    int value;
    int index;
    struct s_node *next;
    struct s_node *prev;
}   t_node;

typedef enum e_strategy{
    STRATEGY_ADAPTIVE = 0,
    STRATEGY_SIMPLE,
    STRATEGY_MEDIUM,
    STRATEGY_COMPLEX,
} t_strategy;

typedef struct s_bench {
    int     enabled;
    int     sa_count;
    int     sb_count;
    int     ss_count;
    int     pa_count;
    int     pb_count;
    int     ra_count;
    int     rb_count;
    int     rr_count;
    int     rra_count;
    int     rrb_count;
    int     rrr_count;
    int     total_ops;
    double  disorder;
    t_strategy  strategy;
} t_bench;

void stack_clear(t_node **stack);
int parse_args(int ac, char **av, t_node **a, t_bench *bench);
#endif