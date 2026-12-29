# include "codexion.h"

	//pthread_mutex_t monitor; // detects burnouts, stops the simulation
	// or stops if every coder compliled number_of_compiles_required times.
	// pthread_cond_timedwait() può far attendere il monitor fino a una scadenza o a una notifica
	//pthread_mutex_t log_print;
	//t_input_args *args;
	// When a coder finishes compiling, they put both dongles back on the table and start debugging. Once debugging is done, they start refactoring. The simulation stops when a coder burns out due to lack of compiling.
	// Every coder needs to compile regularly and should never burn out.
	// Coders do not know if another coder is about to burn out.
	// Coders do not communicate with each other.
	// Coders should avoid burnout!

static uint8_t dongles_initializer(t_coworking_hub *hub)
{
	// Inizializzato dongles
	// Inizializzati dentro dongles: lock (mutex_init)
	uint16_t	i;

	i = 0;
	hub->dongles = malloc(hub->args->coders_nb * sizeof(t_dongle));
	if (!hub->dongles)
		return (3);
	while (i < hub->args->coders_nb)
	{
		if (pthread_mutex_init(&hub->dongles[i].lock, NULL))
		{
			while (i-- > 0)
				pthread_mutex_destroy(&hub->dongles[i].lock);
			return (3);
		}
		i++;
	}
	i = 0;
	while (i < hub->args->coders_nb)
	{
		hub->dongles[i].starting_cooldown_time = 0;
		hub->dongles[i].available = true;
		i++;
	}
	return (0);
}

static uint8_t hub_locks_initializer(t_coworking_hub *hub)
{
	if (pthread_mutex_init(&hub->thread_id_assignment, NULL))
		return (pthread_mutex_destroy(&hub->thread_id_assignment), 4);	
	if (pthread_mutex_init(&hub->log_print, NULL))
		return (pthread_mutex_destroy(&hub->log_print), 4);
	if (pthread_cond_init(&hub->cond, NULL))
		return (pthread_cond_destroy(&hub->cond), 4);
	return (0);
}

long long ms_epoch_time()
{
	struct timeval start;
	long long ms;
	
	if (gettimeofday(&start, NULL) == -1)
		return (-1);
	ms = (long long)start.tv_sec * 1000 + start.tv_usec / 1000;
	return (ms);
}

static uint8_t coders_initializer(t_coworking_hub *hub)
{
	// inizializzato coders
	// Inizializzati dentro coders: state, compile_counter, start
	uint16_t	i;

	i = 0;
	hub->coders = malloc(hub->args->coders_nb * sizeof(t_coder));
	if (!hub->coders)
		return (2);
	while (i < hub->args->coders_nb)
	{
		hub->coders[i].id = i;
		hub->coders[i].compile_counter = 0;
		hub->coders[i].last_compile_start = 0;
		hub->coders[i].left_dongle = i;
		if (i != (hub->args->coders_nb - 1))
			hub->coders[i].right_dongle = i + 1;
		else
			hub->coders[i].right_dongle = 0;
		i++;
	}
	return (0);
}

int8_t	hub_initializer(t_coworking_hub *hub)
{
	uint8_t	rc;

	hub->start_simulation_counter = 0;
	hub->start_simulation_time = 0;
	if ((rc = coders_initializer(hub)) != 0)
		return (rc);
	if ((rc = dongles_initializer(hub)) != 0)
		return (rc);
	if ((rc = hub_locks_initializer(hub)) != 0)
		return (rc);
	return (0);
}
