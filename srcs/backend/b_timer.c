/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_timer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 20:03:45 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/10 16:23:37 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/backend.h"

//SECTION - defines

#define TIMERS_B_TIME	\
(const int [])\
{\
	[TIMB_ID_WAIT] = 20e6, \
	[TIMB_MATCHMAKING] = 30e6, \
	[TIMB_BFS] = (GAME_SPEED) * 15, \
	[TIMB_MOVE] = (GAME_SPEED), \
	[TIMB_MOVE_STUN] = GAME_SPEED * 6, \
	[TIMB_CLIENT_CHECK] = GAME_SPEED * 10,\
	[TIMB_TEST] = 4e6, \
	[TIMB_NUM] = 0 \
}

static void	B_timeHandler_id_wait(t_B *back);
static void	B_timeHandler_matchmaking(t_B *back);
static void	B_timeHandler_bfs(t_B *back);
static void	B_timeHandler_move(t_B *back);
static void	B_timeHandler_move_stun(t_B *back);
static void	B_timeHandler_client_check(t_B *back);
static void	B_timeHandler_test(t_B *back);

#define TIMERS_B_HANDLER	\
(void (*[])(t_B*))\
{\
	[TIMB_ID_WAIT] = B_timeHandler_id_wait, \
	[TIMB_MATCHMAKING] = B_timeHandler_matchmaking, \
	[TIMB_MOVE] = B_timeHandler_move, \
	[TIMB_MOVE_STUN] = B_timeHandler_move_stun, \
	[TIMB_BFS] = B_timeHandler_bfs, \
	[TIMB_TEST] = B_timeHandler_test, \
	[TIMB_CLIENT_CHECK] = B_timeHandler_client_check,\
	[TIMB_NUM] = NULL \
}

//SECTION - init

void	B_timer_start(t_B *back)
{
	for (int i = 0; i != TIMB_NUM; i++)
	{
		timer_init(&back->timers[i], TIMERS_B_TIME[i], \
		(void *)TIMERS_B_HANDLER[i], back);
		back->timers[i].freeze = true;
	}
	if (back->proc->info.is_ai == false)
		back->timers[TIMB_BFS].handler = NULL;
	back->timers[TIMB_TEST].freeze = false;
	debug_log_int(back->proc, "time to timb_move: %d", back->timers[TIMB_MOVE].start);
}

static void	B_timeHandler_id_wait(t_B *back)
{
	back->proc->info.error = true;
	back->power_on = false;
	debug_log(back->proc, "ID timer's up");
}

static void	B_timeHandler_matchmaking(t_B *back)
{
	debug_log(back->proc, "Matchmaking timer's up");
	back->timeout_matchmaking = true;
}

static void	B_timeHandler_bfs(t_B *back)
{
	(void)back;
	return ;
	if (!back->p_target)
	{
		if (B_ai_target(back) == false)
			B_stop(back);
		else
			return ;
	}
	//debug_log(back->proc, "bfs update");
	if (B_pathfinding(back) == true)
	{
		sem_wait(&back->proc->shared->s_player);
		back->p_self->is_stop = false;
		sem_post(&back->proc->shared->s_player);
	}
}

static void	B_timeHandler_move(t_B *back)
{
	// bool	pushed;

	B_kart_move(back);
	// sem_wait(&back->proc->shared->s_player);
	// pushed = back->p_self->is_stun == false && back->p_self->is_push == false;
	// sem_post(&back->proc->shared->s_player);
	// if (pushed)
	// {
	// 	B_kart_move(back);
	// 	sem_wait(&back->proc->shared->s_player);
	// 	back->p_self->is_push = false;
	// 	sem_post(&back->proc->shared->s_player);
	// }
}

static void	B_timeHandler_move_stun(t_B *back)
{
	//back->timers[TIMB_MOVE_STUN].freeze = true;
	sem_wait(&back->proc->shared->s_player);
	back->p_self->is_stun = false;
	sem_post(&back->proc->shared->s_player);
}

static void	B_timeHandler_client_check(t_B *back)
{
	bool	is_last;

	sem_wait(&back->proc->shared->s_gen);
	is_last = back->proc->shared->n_client <= 2;
	sem_post(&back->proc->shared->s_gen);
	if (is_last)
	{
		debug_log(back->proc, "It seems I am alone.. well, goodnight");
		B_stop(back);
	}
}

static void	B_timeHandler_test(t_B *back)
{
	(void)back;
	if (!back->p_self)
		return ;
	if (back->p_self->team == INFO_TEAM_GREEN)
		debug_drawBfs(back);
}
