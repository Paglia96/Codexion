# include "codexion.h"

//monitor_on_coders()
//{
//	Qui entra il monitor thread
//	Ogni quanto ci entra? Ogni volta che finisce un refactor?
//	-per ogni coder controlla
//		- se sta in COMPILE: che il time_to_burnout sia < di (ora meno start). Else lo mandi in bournout (n n "burned out") e fermi la simulazione
//		-se ha raggiunto il number_of_compiles_required. Se tutti lo hanno raggiunto (flag++ dentro al while e se alla fine flag == n_coders blocchi la simulazione)
//}

static void monitor_answers_the_roll_call(t_coworking_hub *hub)
{
	pthread_mutex_lock(&hub->thread_id_assignment);
	while (hub->start_simulation_counter != hub->args->coders_nb) // solo dopo che tutti i thread hanno risposto all'appello aumenta simulation counter di uno, altrimenti un thread rischierebbe di riceve id sbagliato
		pthread_cond_wait(&hub->ready_cond, &hub->thread_id_assignment);
	hub->start_simulation_counter += 1;
	pthread_cond_signal(&hub->ready_cond); // sveglia il main
	pthread_mutex_unlock(&hub->thread_id_assignment); // questo forse posso non rilasciarlo fin quando il thread non ha finito di compilare

	// qui lascio andare avanti monitor senza farlo svegliare dal main, al contrario degli altri thread. Semplicemente farà un controllo sul fatto chegli altri thread abbiano iniziato la simulazione checkando se il tempo di inizio della simulazione è diverso da 0 (esiste).
	
	// meglio che il monitor afferri il mutex di un coder mentre legge la variabile last_compile_start
}

void *monitor_routine(void *pthread_create_arg)
{
	t_coworking_hub *hub;

	hub = (t_coworking_hub *) pthread_create_arg;

	monitor_answers_the_roll_call(hub);

	// print di test
	pthread_mutex_lock(&hub->log_print);
	printf("MONITOR - sim_counter %d\n", hub->start_simulation_counter);
	pthread_mutex_unlock(&hub->log_print);

	// se lo stato di un coder è burnout, chiudi tutto
	return (NULL);
}
