// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   time.c                                             :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2026/11/11 18:10:52 by alerusso42        #+#    #+#             */
// /*   Updated: 2026/11/22 12:38:29 by alerusso42       ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

#include "../../includes/frontend.h"

//SECTION - defines

#define TIMERS_TIME	\
(const int [])\
{\
	[TIM_FPS] = FRAME_TIME, \
	[TIM_SECOND] = 1e6, \
	[TIM_END] = 2e6, \
	[TIM_RENDER] = 1e1, \
	[TIM_ANIMATION] = GAME_SPEED,\
	[TIM_TEST] = 5000e3, \
	[TIM_NUM] = 0 \
}

void	F_timeHandler_fps(t_F *front);
void	F_timeHandler_second(t_F *front);
void	F_timeHandler_endCheck(t_F *front);
void	F_timeHandler_firstRender(t_F *front);
void	F_timeHandler_animation(t_F *front);
void	F_timeHandler_test(t_F *front);

#define TIMERS_HANDLER	\
(void (*[])(t_F*))\
{\
	[TIM_FPS] = F_timeHandler_fps, \
	[TIM_SECOND] = F_timeHandler_second, \
	[TIM_END] = F_timeHandler_endCheck, \
	[TIM_RENDER] = F_timeHandler_firstRender, \
	[TIM_ANIMATION] = F_timeHandler_animation, \
	[TIM_TEST] = F_timeHandler_test, \
	[TIM_NUM] = NULL \
}

//SECTION - init

//initialize frontend timers, using TIMERS_HANDLER table.
void	F_timeStart(t_F *front)
{
	for (int i = 0; i != TIM_NUM; i++)
	{
		timer_init(&front->timers[i], TIMERS_TIME[i], \
		(void *)TIMERS_HANDLER[i], front);
	}
	front->timers[TIM_FPS].reverse_activation = true;
}

//SECTION - handlers implementation

void	F_timeHandler_fps(t_F *front)
{
	t_timer	*timer;

	timer = &front->timers[TIM_FPS];
	SDL_Delay(((double)timer->_curr / 1000) + 0.5);
	timer_reset(timer);
	front->fps_count++;
}

void	F_timeHandler_second(t_F *front)
{
	front->fps = front->fps_count;
	front->fps_count = 0;
	F_sentenceUpdate(front, TEXT_GLOBAL_FPS, NULL);
}

void	F_timeHandler_endCheck(t_F *front)
{
	bool	alone;

	cs_lock(front->proc, S_LOCK_GEN);
	alone = front->proc->shared->n_client <= 1; 
	cs_unlock(front->proc, S_LOCK_GEN);
	if (alone && front->proc->info.is_ai == true)
		front->power_on = false;
}

//one time handler to delay rendering
void	F_timeHandler_firstRender(t_F *front)
{
	F_screen_resizer(front);
	SDL_RenderClear(front->sdl.renderer);
	F_render_all(front);
	front->timers[TIM_RENDER].freeze = true;
}

//update animations
void	F_timeHandler_animation(t_F *front)
{
	front->anim++;
}

void	F_timeHandler_test(t_F *front)
{
	(void)front;
	// debug_log(front->proc, "test");
}
