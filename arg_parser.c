# include "codexion.h"



static void	input_struct_initializer(
		int value, t_input_args *input_args, uint8_t i
	)
{
	if (i == 1)
		input_args->coders_nb = value;
	else if (i == 2)
		input_args->time_to_burnout = value;
	else if (i == 3)
		input_args->time_to_compile = value;
	else if (i == 4)
		input_args->time_to_debug = value;
	else if (i == 5)
		input_args->time_to_refactor = value;
	else if (i == 6)
		input_args->number_of_compiles_required = value;
	else
		input_args->dongle_cooldown = value;
}


static int	ft_atoi(const char *nptr)
{
	long	nb;
	int	i;

	i = 0;
	nb = -1;
	if (nptr[i] == '+')
		i++;
	if (nptr[i] >= '0' && nptr[i] <= '9')
		nb = 0;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		nb = nb * 10 + (nptr[i] - '0');
		i++;
	}
	if (nb < 0 || nptr[i])
		fprintf(stderr, NB_MUST_BE_A_POSITIVE_NUMBER);
	else if (nb >= 0 && nb <= INT_MAX)
		return ((int) nb);
	else
		fprintf(stderr, NB_BIGGER_THAN_INTMAX);
	return (-1);
}


//void print_parsed(t_input_args *a)
//{
//	printf("%d %d %d %d %d %d %d %s\n", a->coders_nb, a->time_to_burnout, a->time_to_compile, a->time_to_debug, a->time_to_refactor, a->number_of_compiles_required, a->dongle_cooldown, a->scheduler);
//	fflush(stdout);
//}


int8_t	args_parser(
		int argc, char **argv, t_coworking_hub **hub
	)
{
	uint8_t i;
	int nb;
	
	if (argc != 9)
		return(fprintf(stderr, INVALID_NB_OF_ARGS), -1);
	*hub = malloc(sizeof(t_coworking_hub));
	if (!hub)
		return (1);
	(*hub)->args = malloc(sizeof(t_input_args));
	if (!(*hub)->args)
		return (1);
	i = 1;
	while (i < 8)
	{
		nb = ft_atoi(argv[i]);
		if (nb < 0)
			return (1);
		else if (i == 1 && nb < 1)
			return(fprintf(stderr, NB_OF_CODERS_ERR), 1);
		input_struct_initializer(nb, (*hub)->args, i);
		i++;
	}
	if (strcmp(argv[i], "fifo") && strcmp(argv[i], "edf"))
		return(fprintf(stderr, SCHEDULER_ERR), 1);
	(*hub)->args->scheduler = argv[i];
	return (0);
}
