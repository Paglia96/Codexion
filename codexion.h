# ifndef CODEXION_H
# define CODEXION_H

# include <stdint.h>
# include <pthread.h>
# include <stdlib.h>
# include <string.h>
# include <stdio.h>
# include <time.h>
# include <sys/time.h>
# include <limits.h>
# include <unistd.h>
# include <stdbool.h>

// CODEXION ERRORS
# define NB_MUST_BE_A_POSITIVE_NUMBER \
	"Only digits and an initial '+' accepted for " \
	"the first seven required arguments!\n"
# define NB_BIGGER_THAN_INTMAX "Input numbers must be less than INTMAX\n"
# define INVALID_NB_OF_ARGS \
	"You must submit the following arguments:\n" \
	"1. number_of_coders: int (1-INT_MAX)\n" \
	"2. time_to_burnout (in milliseconds): int (0-INT_MAX)\n" \
	"3. time_to_compile (in milliseconds): int (0-INT_MAX)\n" \
	"4. time_to_debug (in milliseconds): int (0-INT_MAX)\n" \
	"5. time_to_refactor (in milliseconds): int (0-INT_MAX)\n" \
	"6. number_of_compiles_required: int (0-INT_MAX)\n" \
	"7. dongle_cooldown (in milliseconds): int (0-INT_MAX)\n" \
	"8. scheduler: \"fifo\" or \"edf\"\n"
# define SCHEDULER_ERR \
	"Accepted scheduler input values: \"fifo\", \"edf\"\n"
# define NB_OF_CODERS_ERR "Number of coders must be more than 0\n"

// STRUCTS

typedef struct s_input_args
{
	int coders_nb;
	int time_to_burnout; // if a coder did not start compiling within time_to_burnout milliseconds since the beginning of their last compile or the beginning of the simulation, they burn out.
	int time_to_compile; // time it takes for a coder to compile. During that time, they must hold two dongles.
	int time_to_debug; // time a coder will spend debugging
	int time_to_refactor; // time a coder will spend refactoring. After completing the coder will immediately attempt to acquire dongles and start compiling again.
	int number_of_compiles_required; // if all coders have compiled at least this many times, the simulation stops. Otherwise, it stops when a coder burns out.

	int dongle_cooldown; // after being released, a dongle is unavailable until its cooldown has passed.
	char *scheduler; // fifo/edf/lifo: used by dongles to decide who gets them when multiple coders request them.
} t_input_args;


typedef struct s_coder
{
	uint16_t id;
	uint16_t left_dongle;
	uint16_t right_dongle;
	long long last_compile_start; // letto dallo scheduler
	int compile_counter;
} t_coder;

typedef struct s_dongle
{
	pthread_mutex_t lock;
	bool available;
	long long starting_cooldown_time; // letto dal coder per capire se deve aspettare x tempo prima di usare il dongle
} t_dongle;

typedef struct s_coworking_hub
{
	uint16_t start_simulation_counter; // coder threads e monitor thread incrementano di 1
	long long start_simulation_time;
	pthread_t *threads;
	t_coder *coders;
	t_dongle *dongles;
	pthread_t monitor; // detects burnouts, stops the simulation
	// or stops if every coder compliled number_of_compiles_required times.
	// pthread_cond_timedwait() può far attendere il monitor fino a una scadenza o a una notifica
	pthread_mutex_t log_print;
	pthread_mutex_t dongle_acquisition;
	pthread_mutex_t thread_id_assignment;
	pthread_cond_t cond;
	pthread_cond_t ready_cond;
	t_input_args *args;
	// When a coder finishes compiling, they put both dongles back on the table and start debugging. Once debugging is done, they start refactoring. The simulation stops when a coder burns out due to lack of compiling.
	// Every coder needs to compile regularly and should never burn out.
	// Coders do not know if another coder is about to burn out.
	// Coders do not communicate with each other.
	// Coders should avoid burnout!
} t_coworking_hub; // circular co-working hub of coders


// MAIN THREAD JOBS (function pointer)

typedef int8_t (*t_main_thread_job)(t_coworking_hub *);

// FUNCTIONS

long long ms_epoch_time();

// arg_parser.c

int8_t	args_parser(int argc, char **argv, t_coworking_hub **hub);
void print_parsed(t_input_args *args);
int8_t	hub_initializer(t_coworking_hub *hub);

// main_thread.c
int8_t threads_creation(t_coworking_hub *hub);
int8_t roll_call_and_start_simulation(t_coworking_hub *hub);
int8_t main_thread_waits_till_coders_end_jobs(t_coworking_hub *hub);

// monitor_thread.c
void *monitor_routine(void *pthread_create_arg);

// coder_thread.c
void *coder_jobs(void *pthread_create_arg);

# endif
