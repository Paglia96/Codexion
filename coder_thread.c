# include "codexion.h"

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
int8_t	custom_usleep(
		t_coworking_hub *hub,
		uint16_t thread_id,
		uint16_t left_d,
		uint16_t right_d
		)
{
	long long now;
	long long job_end_time;
	long long time_to_wait_ms;
	long long end_cd_time;
	long long most_recent_cd;
	long long dongles_cooldown;
	
	job_end_time = 
		hub->coders[thread_id].last_compile_start + 
		hub->args->time_to_compile;
	if (hub->dongles[left_d].starting_cooldown_time >= 
			hub->dongles[right_d].starting_cooldown_time)
		most_recent_cd = hub->dongles[left_d].starting_cooldown_time;
	else
		most_recent_cd = hub->dongles[right_d].starting_cooldown_time;
	end_cd_time = most_recent_cd + hub->args->dongle_cooldown;
	if (end_cd_time <= hub->coders[thread_id].last_compile_start)
		dongles_cooldown = 0;
	else
		dongles_cooldown = end_cd_time - hub->coders[thread_id].last_compile_start;

	now = ms_epoch_time();
	// controllo
	time_to_wait_ms = dongles_cooldown + (job_end_time - now);
	// fprintf(stderr, "TIME TO SLEEP: %lld\n", time_to_wait_ms);
	usleep(time_to_wait_ms * 1000);
	// controllo
	return (0);
}


int8_t print_log(char *job, t_coworking_hub * hub, uint16_t thread_id, long long ms)
{
	pthread_mutex_lock(&hub->log_print);
	printf("%lld %d %s\n", ms, thread_id, job);
	pthread_mutex_unlock(&hub->log_print);
	//CONTROLLO SUL RC del lock
	return (0);
}

uint8_t compile(t_coworking_hub *hub, uint16_t thread_id)
{
	uint16_t left_d;
	uint16_t right_d;
	long long ms;
//	pthread_mutex_lock(pthread_mutex_t *mutex);
//	pthread_cond_broadcast(pthread_cond_t *cond);
//	while(!dongles_available()) // or !scheduler_compliant())
//    	pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex);
//	locko già qui le pennette o sotto?
//    pthread_mutex_unlock(pthread_mutex_t *mutex);
//  unlock(lock_variable)
    left_d = hub->coders[thread_id].left_dongle;
	right_d = hub->coders[thread_id].right_dongle;

	// LOCK DONGLES
	ms = ms_epoch_time();
	// CONTROLLO VALORE DI RITORNO DI MS_EPOCH_TIME (< 0 = errore!)
	pthread_mutex_lock(&hub->dongles[left_d].lock);
	print_log("has taken a dongle", hub, thread_id, ms - hub->start_simulation_time);//CONTROLLO SUL RETURN
	ms = ms_epoch_time();
	// CONTROLLO VALORE DI RITORNO DI MS_EPOCH_TIME (< 0 = errore!)
	pthread_mutex_lock(&hub->dongles[right_d].lock);
	print_log("has taken a dongle", hub, thread_id, ms - hub->start_simulation_time);//CONTROLLO SUL RETURN

	// INIZIO COMPILAZIONE
	ms = ms_epoch_time();
	// CONTROLLO VALORE DI RITORNO DI MS_EPOCH_TIME (< 0 = errore!)
	hub->coders[thread_id].last_compile_start = ms;
	print_log("is compiling", hub, thread_id, ms - hub->start_simulation_time); // CONTROLLO SUL RETURN
	custom_usleep(hub, thread_id, left_d, right_d);
	// controlla il return

	// FINE COMPILAZIONE
	ms = ms_epoch_time();
	// CONTROLLO VALORE DI RITORNO DI MS_EPOCH_TIME (< 0 = errore!)
	pthread_mutex_unlock(&hub->dongles[left_d].lock);
	pthread_mutex_unlock(&hub->dongles[right_d].lock);
	hub->dongles[left_d].starting_cooldown_time = ms;
	hub->dongles[right_d].starting_cooldown_time = ms;
	
	hub->coders[thread_id].compile_counter += 1; 

	return (0);
}


static void answer_the_roll_call_and_wait_start_signal(
		t_coworking_hub *hub, uint16_t *thread_id
		)
{
	pthread_mutex_lock(&hub->thread_id_assignment);
	*thread_id = hub->start_simulation_counter;//stack unica per ogni thread
	hub->start_simulation_counter += 1;
	pthread_cond_broadcast(&hub->ready_cond); // sveglia monitor e main
	//printf("thread id: %d - sim_counter %d\n", *thread_id, hub->start_simulation_counter);
	
	while (!hub->coders[(*thread_id)].last_compile_start)
		pthread_cond_wait(&hub->cond, &hub->thread_id_assignment);
	pthread_mutex_unlock(&hub->thread_id_assignment); // questo forse posso non rilasciarlo fin quando il thread non ha finito di compilare
}



void *coder_jobs(void *pthread_create_arg)
{
	t_coworking_hub *hub;
	uint16_t thread_id;

	hub = (t_coworking_hub *) pthread_create_arg;
	//errors = 0;

	answer_the_roll_call_and_wait_start_signal(hub, &thread_id); // rispondere all'appello

	// print di test
//	pthread_mutex_lock(&hub->log_print);
//	printf("thread id: %d - sim_counter %d\n", thread_id, hub->start_simulation_counter);
//	pthread_mutex_unlock(&hub->log_print);

	compile(hub, thread_id);
	// controlla valore di ritorno

//	while(true)
//	{ 
//	}
//		errors += dongles_acquisition();
//		errors += compile();
//		errors += dongles_release();
//		errors += debug();
//		errors += refactor();
	return (NULL);
}
