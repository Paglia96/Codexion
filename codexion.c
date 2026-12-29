# include "codexion.h"

//To prevent coders from duplicating dongles, you must protect each dongle’s state with a mutex (pthread_mutex_t). A condition variable (pthread_cond_t) may be used to manage waiting queues.
//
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
// Gestione errori:
// Numero troppo alto di thread: pthread_create fallisce, dai un messaggio di errore specifico
// pthread_mutex_lock e unlock e cond_wait: returnano 0 se tutto ok ma devi propagare l'errore se esce fuori e risolvere le varie fasi
