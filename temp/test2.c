
#include <stdio.h>

typedef enum e_strategy
{
	STRATEGY_ADAPTIVE = 0,
	STRATEGY_SIMPLE,
	STRATEGY_MEDIUM,
	STRATEGY_COMPLEX
}	t_strategy;

typedef struct s_bench
{
	int			enabled;
	int			sa_count;
	int			sb_count;
	int			pa_count;
	int			pb_count;
	int			total_ops;
	double		disorder;
	t_strategy	strategy;
}	t_bench;

/* Print all structure fields */
void	print_bench(char *title, t_bench bench)
{
	printf("\n===== %s =====\n", title);
	printf("Enabled:   %d\n", bench.enabled);
	printf("SA count:  %d\n", bench.sa_count);
	printf("SB count:  %d\n", bench.sb_count);
	printf("PA count:  %d\n", bench.pa_count);
	printf("PB count:  %d\n", bench.pb_count);
	printf("Total:     %d\n", bench.total_ops);
	printf("Disorder:  %.2f\n", bench.disorder);
	printf("Strategy:  %d\n", bench.strategy);
}

int	main(void)
{
	/* Example 1: Initialize everything to zero */
	t_bench bench1 = {0};

	print_bench("EXAMPLE 1: {0}", bench1);

	/* Example 2: Initialize using compound literal */
	t_bench bench2;

	bench2 = (t_bench){0};

	print_bench("EXAMPLE 2: (t_bench){0}", bench2);

	/* Example 3: Initialize specific fields */
	t_bench bench3 = {
		.enabled = 1,
		.sa_count = 5,
		.sb_count = 3,
		.pa_count = 4,
		.total_ops = 12,
		.disorder = 0.75,
		.strategy = STRATEGY_SIMPLE
	};

	print_bench("EXAMPLE 3: Designated initializer", bench3);

	/* Example 4: Initialize fields by position */
	t_bench bench4 = {
		1,      /* enabled */
		10,     /* sa_count */
		5,      /* sb_count */
		2,      /* pa_count */
		3,      /* pb_count */
		20,     /* total_ops */
		0.50,   /* disorder */
		STRATEGY_MEDIUM
	};

	print_bench("EXAMPLE 4: Positional initializer", bench4);

	/* Example 5: Modify an existing structure */
	t_bench bench5 = {0};

	bench5.enabled = 1;
	bench5.sa_count = 8;
	bench5.strategy = STRATEGY_COMPLEX;

	print_bench("EXAMPLE 5: Modify after initialization", bench5);

	/* Example 6: Reset an existing structure */
	bench5 = (t_bench){0};

	print_bench("EXAMPLE 6: Reset structure", bench5);

	return (0);
}
