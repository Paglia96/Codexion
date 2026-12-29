# include "codexion.h"

int8_t threads_creation(t_coworking_hub *hub)
{
	uint16_t i;

	i = 0;
	if (pthread_create(&hub->monitor, NULL, monitor_routine, hub))
		return(4); // controlla il numero di errore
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

int8_t main_thread_waits_till_coders_end_jobs(t_coworking_hub *hub)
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
	rc = pthread_join(hub->monitor, NULL);
	if (rc)
		return (rc); // gestisci errore, messo numero a caso
	return (0);
}

static int8_t set_starting_time(t_coworking_hub *hub)
{
	long long milliseconds;
	uint16_t i;

	milliseconds = ms_epoch_time();
	if (milliseconds < 0)
		return (10); // controlla codice di errore
	i = 0;
	while (i < hub->args->coders_nb)
	{
		hub->coders[i].last_compile_start = milliseconds;
		i++;
	}
	hub->start_simulation_time = ms_epoch_time();
	if (hub->start_simulation_time < 0)
		return (10); // controlla codice di errore
	return (0);
}

int8_t roll_call_and_start_simulation(t_coworking_hub *hub)
{
	pthread_mutex_lock(&hub->thread_id_assignment);
	while (hub->start_simulation_counter != (hub->args->coders_nb + 1)) // il + 1 lo mette il monitor thread
		pthread_cond_wait(&hub->ready_cond, &hub->thread_id_assignment);
		// controlla valore di ritorno
	set_starting_time(hub);
	pthread_cond_broadcast(&hub->cond);
	pthread_mutex_unlock(&hub->thread_id_assignment);	
	return (0);
}
