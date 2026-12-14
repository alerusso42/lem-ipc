/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 15:13:11 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/14 14:03:11 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/lem-ipc.h"

static void	_shm_init(t_proc *shared);
static void	_msgq_init(t_proc *proc);

/**
 * @brief setups the shared memory
 * 
 * @param proc ptr to proc
 */
void	setup(t_proc *proc, char **argv)
{
	int	fd;
	int	n_client;
	int	n_team;

	*proc = (t_proc){0};
	proc->msg_fd = -1;
	parse_argv(proc, argv);
	//NOTE - if two processes becomes master, _shm_init handles it
	proc->info.is_master = access("/dev/shm" SHM_FILE, F_OK) == -1;
	errno = 0;
	fd = shm_open(SHM_FILE, O_RDWR | O_CREAT, 0666);
	if (fd == -1)
		error(proc, "shm_open failed");
	proc->shared = mmap(NULL, sizeof(t_shared), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (proc == (void *)-1)
		return (close(fd), error(proc, "mmap failed"));
	if (ftruncate(fd, sizeof(t_shared)) != 0)
		return (close(fd), error(proc, "ftruncate failed"));
	close(fd);
	if (proc->info.is_master == true)
		_shm_init(proc);
	else
	{
		while (proc->shared->is_init != -1)
			usleep(1000);//wait initialization
	}
	_msgq_init(proc);
	cs_lock(proc, S_LOCK_GEN);
	n_client = ++proc->shared->n_client;
	if (proc->info.is_master == false)
		proc->id = proc->shared->id_count++;
	if (proc->shared->id_count == INT_MIN)
		proc->shared->id_count = proc->shared->n_client + 1;
	n_team = proc->shared->n_team;
	cs_unlock(proc, S_LOCK_GEN);
	if (proc->info.is_master == false && cs_isMatchStart(proc) == true)
		return (warning(proc, "Match is started"));
	debug_log_int(proc, "Number of active clients: %d", n_client);
	if (proc->info.is_master == false && proc->info.team >= n_team + 1)
		warning(proc, "in the choosen number of teams, your color does not exist.");
}

/**
 * @brief tries to extended shm memory.
 * 
 * @param proc 
 * @param size the size to add to the shared memory block
 * @return true if succeed
 * @return false if fails
 */
bool	shm_extend(t_proc *proc, size_t size)
{
	bool		failure;
	t_shared	*tmp;
	int			fd;

	size = proc->shared->shm_size + size;
	fd = shm_open(SHM_FILE, O_RDWR | O_CREAT, 0666);
	if (fd == -1)
		return (false);
	tmp = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (tmp == (void *)-1)
		return (close(fd), false);
	munmap(proc->shared, proc->shared->shm_size);
	proc->shared = tmp;
	cs_lock(proc, S_ALL_LOCK);
	failure = ftruncate(fd, size) != 0;
	cs_unlock(proc, S_ALL_LOCK);
	close(fd);
	if (failure == false)
		proc->shared->shm_size = size;
	return (failure == false);
}

/**
 * @brief used by clients to update their t_proc struct with:
 * 
 * ```md
 * - shared map array
 * - shared player info array
 * ```
 * 
 * @param proc 
 * @return true = success, 
 * @return false = failure
 */
bool	shm_update(t_proc *proc)
{
	t_shared	*tmp;
	int			fd;
	size_t		size;

	size = proc->shared->shm_size;
	fd = shm_open(SHM_FILE, O_RDWR | O_CREAT, 0666);
	if (fd == -1)
		return (false);
	tmp = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (tmp == (void *)-1)
		return (close(fd), false);
	munmap(proc->shared, sizeof(t_shared));
	proc->shared = tmp;
	proc->map = (t_grid *)proc->shared->heap;
	proc->players = (t_player *)(proc->shared->heap + proc->shared->offset_player);
	return (true);
}

/**
 * @brief initialize shared memory and semaphore, if does not exist yet.\
 * 
 * an atomic variable checks that two masters cannot exist
 * 
 * @param proc 
 */
static void	_shm_init(t_proc *proc)
{
	if (++proc->shared->is_init != 1)
	{
		munmap(proc->shared, sizeof(proc->shared));
		err_printf("two master detected.\n");
		exit(1);
	}
	proc->shared->shm_size = sizeof(t_shared);
	if (sem_init(&proc->shared->s_gen, 1, 1) != 0)
		error(proc, "sem_init failed");
	if (sem_init(&proc->shared->s_print, 1, 1) != 0)
		error(proc, "sem_init failed");
	if (sem_init(&proc->shared->s_map, 1, 1) != 0)
		error(proc, "sem_init failed");
	if (sem_init(&proc->shared->s_player, 1, 1) != 0)
		error(proc, "sem_init failed");
	proc->shared->id_count = 3;//1 is reserved for SDL3 frontend, 2 for master
	proc->shared->id_highest = MSGID_MASTER;
	proc->shared->n_team = proc->info.num_team;
	proc->info.is_id_ok = true;
	proc->id = MSGID_MASTER;
	debug_log(proc, "$Yshared memory created..$Z");
	proc->shared->is_init = -1;
}

//	usage of msgget taken from here
//https://stackoverflow.com/questions/49570961/message-queue-msgget-msgsnd-msgrcv-linux-eidrm
//https://stackoverflow.com/questions/7358400/whats-is-purpose-ftok-in-message-queues
static void	_msgq_init(t_proc *proc)
{
	key_t	key;

	key = ftok(MSQ_FILE, 42);
	if (key < 0)
		return (error(proc, "ftok"));
	proc->msg_fd = msgget(key, IPC_CREAT | 0666);
	if (proc->msg_fd < 0)
		return (error(proc, "msgget"));
}
