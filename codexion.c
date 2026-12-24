# include "codexion.h"

//To prevent coders from duplicating dongles, you must protect each dongle’s state with a mutex (pthread_mutex_t). A condition variable (pthread_cond_t) may be used to manage waiting queues.
//
//monitor()
//{
//	Qui entra il monitor thread
//	Ogni quanto ci entra? Ogni volta che finisce un refactor?
//	-per ogni coder controlla
//		- se sta in COMPILE: che il time_to_burnout sia < di (ora meno start). Else lo mandi in bournout (n n "burned out") e fermi la simulazione
//		-se ha raggiunto il number_of_compiles_required. Se tutti lo hanno raggiunto (flag++ dentro al while e se alla fine flag == n_coders blocchi la simulazione)
//}
//
//dongle_cooldown()
//{
//	- quando hanno finito i coder di compilare
//	hub->dongle[i].available = false


/*
dongle acquisition()
	pthread_mutex_lock(&dongle_acquisition);
	while (1) {
		if left and right dongles available e compliance con lo scheduler
			acquire_dongles() locka i mutex di entrambi, available a false
			break
		wait_condizione(&dongle_acquisition, dongle_freed_cond)
	pthread_mutex_unlock(&dongle_acquisition);
}

pthread_cond_broadcast da usare ogni volta che viene liberato un dongle

*/


//	hub->dongle[i].state =  AVAILABLE
//}

//refactor(*hub)
//{
//	- scrivi n n "is refactoring"
//	-usleep(time_to_refactor * 1000) // rilasciando e poi riprendendo il lock immagino
//}
//
//debug(*hub)
//{
//	- scrivi n n "is debugging"
//	- usleep(time_to_debug * 1000) // rilasciando il lock e poi riprendendolo immagino
//}
//
//compile(*hub)
//{
//	- controlla che sia passatto dongle_cooldown time per entrambi i dongle
//	- setta come stato per il coder COMPILE
//	- scrivi quando ottieni un dongle: n n "has taken the dongle"
//	- scrivi n n "is compiling" (i print vanno protetti da un lock)
//	- per time_to_compile tieni due dongle
//	- compile_counter++ 
//	- libera i dongle, il main thread chiama il loro cooldown dopo che returni
//}

static void answer_the_roll_call_and_wait_start_signal(
		t_coworking_hub *hub, uint16_t *thread_id
		)
{
	pthread_mutex_lock(&hub->thread_id_assignment);
	*thread_id = hub->start_simulation_counter;//stack unica per ogni thread
	hub->start_simulation_counter += 1;
	pthread_cond_signal(&hub->ready_cond);
	//printf("thread id: %d - sim_counter %d\n", *thread_id, hub->start_simulation_counter);
	
	while (!hub->coders[(*thread_id)].start)
		pthread_cond_wait(&hub->cond, &hub->thread_id_assignment);
	pthread_mutex_unlock(&hub->thread_id_assignment); // questo forse posso non rilasciarlo fin quando il thread non ha finito di compilare
}

void *coder_jobs(void *pthread_create_arg)
{
	t_coworking_hub *hub;
	uint16_t thread_id;
	//bool no_errors;

	hub = (t_coworking_hub *) pthread_create_arg;
	//no_errors = true

	answer_the_roll_call_and_wait_start_signal(hub, &thread_id); // rispondere all'appello

	pthread_mutex_lock(&hub->log_print);
	printf("thread id: %d - sim_counter %d\n", thread_id, hub->start_simulation_counter);
	pthread_mutex_unlock(&hub->log_print);

// aspetta il segnale dal main di poter iniziare la simulazione

//	while(no_errors)
//	{
//		no_errors = dongles_acquisition();
//		no_errors = compile();
//		no_errors = dongles_release();
//		no_errors = debug();
//		no_errors = refactor();
//	}
	return (NULL);
}

//void print_initialized(t_coworking_hub *hub)
//{
//	int i;
//
//	i = 0;
//	while (i < hub->args->coders_nb)
//	{
//		printf("%d %lld %d\n", hub->coders[i].state, hub->coders[i].start, hub->coders[i].compile_counter);
//		i++;
//	}
//}

void free_heap(t_coworking_hub *hub, int8_t phase)
{
	// stampa messaggi di errore predefiniti a ogni fase
	uint16_t	i;

	i = 0;
	if (phase >= 2) 
	// allocato solo hub->coders
	// richiesto hub
		free(hub->coders);
	if (phase >= 4)
		// allocato hub->dongles e inizializzato hub->dongles.lock
		// richiesto hub e hub->arg
	{
		while (i < hub->args->coders_nb)
		{
			pthread_mutex_destroy(&hub->dongles[i].lock);
			i++;
		}
	}
	if (phase >= 1)
	// allocato solo hub->args
	// richiesto hub
		free(hub->args);
	if (phase >= 3)
	// allocato solo hub->dongles
	// richiesto hub
		free(hub->dongles);
	if (phase >= 5)
	// inizializzati solo hub->monitor e hub->log_print
	// richiesto hub
	{
		pthread_mutex_destroy(&hub->thread_id_assignment);
		pthread_mutex_destroy(&hub->log_print);
		pthread_cond_destroy(&hub->cond);
	}
	free(hub); // allocato solo hub
			   //
}

static int8_t threads_creation(t_coworking_hub *hub)
{
	uint16_t i;

	i = 0;
	hub->threads = malloc(hub->args->coders_nb * sizeof(pthread_t));
	if (!hub->threads)
		return (4); // controlla sia il return corretto
	while (i < hub->args->coders_nb)
	{
		if (pthread_create(&hub->threads[i], NULL, coder_jobs, hub))
			return(4); // controlla il numero e devi anche distruggere i thread già creati
		i++;
	}
	return (0);
}

static int8_t main_thread_waits_till_coders_end_jobs(t_coworking_hub *hub)
{
	uint16_t i;
	uint8_t rc;

	i = 0;
	while (i < hub->args->coders_nb)
	{
		rc = pthread_join(hub->threads[i], NULL);
		if (rc)
			return (rc); // gestisci errore, messo numero a caso
		i++;
	}
	return (0);
}

int8_t set_starting_time(t_coworking_hub *hub)
{
	long long milliseconds;
	uint16_t i;

	milliseconds = ms_epoch_time();
	if (milliseconds < 0)
		return (10); // controlla codice di errore
	i = 0;
	while (i < hub->args->coders_nb)
	{
		hub->coders[i].start = milliseconds;
		i++;
	}
	return (0);
}

int8_t roll_call_and_start_simulation(t_coworking_hub *hub)
{
	pthread_mutex_lock(&hub->thread_id_assignment);
	while (hub->start_simulation_counter != hub->args->coders_nb)
		pthread_cond_wait(&hub->ready_cond, &hub->thread_id_assignment);
		// controlla valore di ritorno
	set_starting_time(hub);
	pthread_cond_broadcast(&hub->cond);
	pthread_mutex_unlock(&hub->thread_id_assignment);	
	return (0);
}

int main(int argc, char **argv)
{
	int8_t rc;
	uint8_t i;
	t_coworking_hub *hub;
	t_main_thread_job steps[4];

	hub = NULL;
	i = 0;
	rc = args_parser(argc, argv, &hub);
	if (rc)
		return(free_heap(hub, rc), 1);
    steps[0] = hub_initializer;
    steps[1] = threads_creation;
    steps[2] = roll_call_and_start_simulation;
    steps[3] = main_thread_waits_till_coders_end_jobs; // gestisci return
	while (i < (sizeof(steps) / sizeof(steps[0])))
	{	
		rc = steps[i](hub);
		if (rc)
			return(free_heap(hub, rc), 1);
		i++;
	}
	return(free_heap(hub, 5), 0);
}
