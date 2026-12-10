
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct s_node
{
    int             value;
    int             index;
    int             pos;
    int             cost;
    int             above_median;
    struct s_node   *next;
    struct s_node   *prev;
}   t_node;

/* Stack helpers */

static int stack_size(t_node *stack)
{
    int size = 0;

    while (stack)
    {
        size++;
        stack = stack->next;
    }
    return (size);
}

static void print_op(char *op)
{
    printf("%s\n", op);
}

static void rotate_up(t_node **stack)
{
    t_node *first;
    t_node *last;

    if (!*stack || !(*stack)->next)
        return;
    first = *stack;
    last = first;
    while (last->next)
        last = last->next;
    *stack = first->next;
    (*stack)->prev = NULL;
    last->next = first;
    first->prev = last;
    first->next = NULL;
}

static void rotate_down(t_node **stack)
{
    t_node *last;
    t_node *before;

    if (!*stack || !(*stack)->next)
        return;
    last = *stack;
    while (last->next)
        last = last->next;
    before = last->prev;
    before->next = NULL;
    last->prev = NULL;
    last->next = *stack;
    (*stack)->prev = last;
    *stack = last;
}

static void ra(t_node **a)
{
    rotate_up(a);
    print_op("ra");
}

static void rb(t_node **b)
{
    rotate_up(b);
    print_op("rb");
}

static void rra(t_node **a)
{
    rotate_down(a);
    print_op("rra");
}

static void rrb(t_node **b)
{
    rotate_down(b);
    print_op("rrb");
}

static void rr(t_node **a, t_node **b)
{
    rotate_up(a);
    rotate_up(b);
    print_op("rr");
}

static void rrr(t_node **a, t_node **b)
{
    rotate_down(a);
    rotate_down(b);
    print_op("rrr");
}

static void sa(t_node **a)
{
    int tmp;

    if (!*a || !(*a)->next)
        return;
    tmp = (*a)->value;
    (*a)->value = (*a)->next->value;
    (*a)->next->value = tmp;
    print_op("sa");
}

static void pa(t_node **a, t_node **b)
{
    t_node *top;

    if (!*b)
        return;
    top = *b;
    *b = top->next;
    if (*b)
        (*b)->prev = NULL;
    top->next = *a;
    if (*a)
        (*a)->prev = top;
    top->prev = NULL;
    *a = top;
    print_op("pa");
}

static void pb(t_node **a, t_node **b)
{
    t_node *top;

    if (!*a)
        return;
    top = *a;
    *a = top->next;
    if (*a)
        (*a)->prev = NULL;
    top->next = *b;
    if (*b)
        (*b)->prev = top;
    top->prev = NULL;
    *b = top;
    print_op("pb");
}

/* Build stack */

static t_node *build_list(int argc, char **argv)
{
    t_node *head;
    t_node *current;
    t_node *new_node;
    int     i;

    head = NULL;
    current = NULL;
    i = 1;
    while (i < argc)
    {
        new_node = malloc(sizeof(t_node));
        if (!new_node)
            return (NULL);
        new_node->value = atoi(argv[i]);
        new_node->index = 0;
        new_node->pos = 0;
        new_node->cost = 0;
        new_node->above_median = 0;
        new_node->next = NULL;
        new_node->prev = current;
        if (!head)
            head = new_node;
        else
            current->next = new_node;
        current = new_node;
        i++;
    }
    return (head);
}

/* Assign sorted indices */

static void compute_indices(t_node *a)
{
    t_node *current;
    t_node *tmp;
    int     rank;

    current = a;
    while (current)
    {
        rank = 0;
        tmp = a;
        while (tmp)
        {
            if (tmp->value < current->value)
                rank++;
            tmp = tmp->next;
        }
        current->index = rank;
        current = current->next;
    }
}

/* Update positions and rotation costs */

static void update_stack(t_node *stack)
{
    t_node *current;
    int     size;
    int     pos;

    size = stack_size(stack);
    pos = 0;
    current = stack;
    while (current)
    {
        current->pos = pos;
        current->above_median = (pos <= size / 2);
        if (pos <= size / 2)
            current->cost = pos;
        else
            current->cost = size - pos;
        current = current->next;
        pos++;
    }
}

/* Find insertion targets */

static t_node *find_target_in_b(t_node *b, int value)
{
    t_node *current;
    t_node *target;

    current = b;
    target = NULL;
    while (current)
    {
        if (current->value < value &&
            (!target || current->value > target->value))
            target = current;
        current = current->next;
    }
    if (target)
        return (target);
    target = b;
    current = b;
    while (current)
    {
        if (current->value > target->value)
            target = current;
        current = current->next;
    }
    return (target);
}

static t_node *find_target_in_a(t_node *a, int value)
{
    t_node *current;
    t_node *target;

    current = a;
    target = NULL;
    while (current)
    {
        if (current->value > value &&
            (!target || current->value < target->value))
            target = current;
        current = current->next;
    }
    if (target)
        return (target);
    target = a;
    current = a;
    while (current)
    {
        if (current->value < target->value)
            target = current;
        current = current->next;
    }
    return (target);
}

/* Calculate total cost */

static int calculate_cost(t_node *a, t_node *b)
{
    if (a->above_median == b->above_median)
    {
        if (a->cost > b->cost)
            return (a->cost);
        return (b->cost);
    }
    return (a->cost + b->cost);
}

/* Execute simultaneous rotations */

static void execute_rotations(t_node **a, t_node **b,
        t_node *node_a, t_node *node_b)
{
    int same_direction;

    same_direction = (node_a->above_median ==
            node_b->above_median);
    if (same_direction && node_a->above_median)
    {
        while (node_a->pos > 0 && node_b->pos > 0)
            rr(a, b);
    }
    else if (same_direction)
    {
        while (node_a->pos < stack_size(*a) - 1 &&
                node_b->pos < stack_size(*b) - 1)
            rrr(a, b);
    }
    while (*a != node_a)
    {
        if (node_a->above_median)
            ra(a);
        else
            rra(a);
    }
    while (*b != node_b)
    {
        if (node_b->above_median)
            rb(b);
        else
            rrb(b);
    }
}

/* Find cheapest node in A */

static t_node *get_cheapest_a(t_node *a, t_node *b)
{
    t_node *current;
    t_node *target;
    t_node *cheapest;
    int     cost;
    int     min_cost;

    cheapest = NULL;
    min_cost = INT_MAX;
    current = a;
    while (current)
    {
        target = find_target_in_b(b, current->value);
        cost = calculate_cost(current, target);
        if (cost < min_cost)
        {
            min_cost = cost;
            cheapest = current;
        }
        current = current->next;
    }
    return (cheapest);
}

/* Phase 1: A to B */

static void turk_a_to_b(t_node **a, t_node **b)
{
    t_node *cheapest;
    t_node *target;

    while (stack_size(*a) > 3)
    {
        update_stack(*a);
        update_stack(*b);
        cheapest = get_cheapest_a(*a, *b);
        target = find_target_in_b(*b, cheapest->value);
        execute_rotations(a, b, cheapest, target);
        pb(a, b);
    }
}

/* Find cheapest node in B */

static t_node *get_cheapest_b(t_node *a, t_node *b)
{
    t_node *current;
    t_node *target;
    t_node *cheapest;
    int     cost;
    int     min_cost;

    cheapest = NULL;
    min_cost = INT_MAX;
    current = b;
    while (current)
    {
        target = find_target_in_a(a, current->value);
        cost = calculate_cost(target, current);
        if (cost < min_cost)
        {
            min_cost = cost;
            cheapest = current;
        }
        current = current->next;
    }
    return (cheapest);
}

/* Phase 2: B to A */

static void turk_b_to_a(t_node **a, t_node **b)
{
    t_node *cheapest;
    t_node *target;

    while (*b)
    {
        update_stack(*a);
        update_stack(*b);
        cheapest = get_cheapest_b(*a, *b);
        target = find_target_in_a(*a, cheapest->value);
        execute_rotations(a, b, target, cheapest);
        pa(a, b);
    }
}

/* Sort exactly three elements */

static void sort_three(t_node **a)
{
    int first;
    int second;
    int third;

    first = (*a)->value;
    second = (*a)->next->value;
    third = (*a)->next->next->value;
    if (first > second && second < third && first < third)
        sa(a);
    else if (first > second && second > third)
    {
        sa(a);
        rra(a);
    }
    else if (first > second && second < third && first > third)
        ra(a);
    else if (first < second && second > third && first < third)
    {
        sa(a);
        ra(a);
    }
    else if (first < second && second > third && first > third)
        rra(a);
}

/* Put smallest element on top */

static void rotate_min_to_top(t_node **a)
{
    t_node *current;
    t_node *min;
    int     size;

    min = *a;
    current = *a;
    while (current)
    {
        if (current->value < min->value)
            min = current;
        current = current->next;
    }
    update_stack(*a);
    size = stack_size(*a);
    while (*a != min)
    {
        if (min->pos <= size / 2)
            ra(a);
        else
            rra(a);
        update_stack(*a);
    }
}

/* Free stack */

static void free_stack(t_node **stack)
{
    t_node *current;
    t_node *next;

    current = *stack;
    while (current)
    {
        next = current->next;
        free(current);
        current = next;
    }
    *stack = NULL;
}

/* Main */

int main(int argc, char **argv)
{
    t_node  *a;
    t_node  *b;

    if (argc < 2)
        return (0);
    a = build_list(argc, argv);
    if (!a)
        return (1);
    b = NULL;
    compute_indices(a);
    if (stack_size(a) == 2)
    {
        if (a->value > a->next->value)
            sa(&a);
    }
    else if (stack_size(a) == 3)
        sort_three(&a);
    else if (stack_size(a) > 3)
    {
        pb(&a, &b);
        pb(&a, &b);
        turk_a_to_b(&a, &b);
        sort_three(&a);
        turk_b_to_a(&a, &b);
        rotate_min_to_top(&a);
    }
    free_stack(&a);
    free_stack(&b);
    return (0);
}
