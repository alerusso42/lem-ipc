/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_log.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 09:28:04 by alerusso42        #+#    #+#             */
/*   Updated: 2026/12/19 14:32:41 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/lem-ipc.h"
#define RED		"$R"
#define MAGENTA	"$M"
#define RESET	"$Z"
#define EMPTY	""

static bool	_print_start(t_proc *proc, const char *msg, t_str **str);
static void	_print_end(t_proc *proc, t_str **ptr);

//SECTION - debug_log

void	debug_log(t_proc *proc, const char *msg)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff);
	_print_end(proc, &str);
}

void	debug_log_int(t_proc *proc, const char *msg, int n)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff, n);
	_print_end(proc, &str);
}

void	debug_log_char(t_proc *proc, const char *msg, const char *s)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff, s);
	_print_end(proc, &str);
}

void	debug_log_char_char(t_proc *proc, const char *msg, const char *s1, const char *s2)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff, s1, s2);
	_print_end(proc, &str);
}

void	debug_log_int_int(t_proc *proc, const char *msg, int n1, int n2)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff, n1, n2);
	_print_end(proc, &str);
}

void	debug_log_int_char(t_proc *proc, const char *msg, int n, const char *s)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff, n, s);
	_print_end(proc, &str);
}

void	debug_log_char_int(t_proc *proc, const char *msg, const char *s, int n)
{
	t_str	*str;

	if (_print_start(proc, msg, &str) == false)
		return ;
	ft_printf(str->buff, s, n);
	_print_end(proc, &str);
}

//SECTION - game prints

void	debug_drawMap(t_proc *proc)
{
	t_match	*match;
	t_str	*str;
	t_str	*str2;

	if (str_new(&str, "\n") != 0)
		return ;
	str_new(&str2, "\n");
	match = &proc->shared->match;
	cs_lock(proc, S_LOCK_MAP);
	for (int i = match->map_topl; i != match->map_area; i++)
	{
		if (i != 0 && i % match->map_x == 0)
			str_printf(str, "%d\n", i);
		if (i != 0 && i % match->map_x == 0)
			str_addr(str2, '\n');
		str_printf(str, "%s", EMOJI_MAP[proc->map[i].val]);
		str_printf(str2, "%c", proc->map[i].val + '0');
	}
	cs_unlock(proc, S_LOCK_MAP);
	debug_log_char_char(proc, "Map print:\nemoji:%s\nascii:%s\n", str->buff, str2->buff);
	str_delete(str);
	str_delete(str2);
}

void	debug_drawTeams(t_proc *proc)
{
	t_str	*str;
	t_match	*match;

	if (str_new(&str, "") != 0)
		return ;
	match = &proc->shared->match;
	cs_lock(proc, S_LOCK_PLAYER);
	for (int i = 0; i != proc->shared->match.player_start_num; i++)
	{
		for (int id_team = 0; id_team != INFO_TEAM_NUM; id_team++)
		{
			if (i == match->team_offset[id_team])
				str_printf(str, "%s TEAM:\n", TEAMS_STR[id_team]);
		}
		if (proc->players[i].is_dead == true)
			continue ;
		str_printf(str, "ID[%d], CLI[%d], COORD[%d], TEAM:[%s]", \
		proc->players[i].id, proc->players[i].client_id, proc->players[i].coord, EMOJI_MAP[proc->players[i].team]);
		if (i != proc->shared->match.player_start_num - 1)
			str_addr(str, '\n');
	}
	cs_unlock(proc, S_LOCK_PLAYER);
	debug_log_char(proc, "Active players print:\n%s", str->buff);
	str_delete(str);
}

//SECTION - utils

static bool	_print_start(t_proc *proc, const char *msg, t_str **ptr)
{
	char	*color;
	char	*reset;
	bool	is_match_start;

	if (str_new(ptr, 32) != 0)
		return (false);
	color = EMPTY;
	reset = EMPTY;
	is_match_start = proc->shared && cs_isMatchStart(proc);
	if (proc->info.error || proc->info.warning)
	{
		color = (proc->info.error) ? RED : MAGENTA;
		reset = RESET;
	}
	if (proc->id == 0)
		str_printf(*ptr, "%s[SETUP]%s: %s\n", color, reset, msg);
	else if (proc->id == MSGID_FRONT)
		str_printf(*ptr, "%s[FRONT]%s: %s\n", color, reset, msg);
	else if (proc->id == MSGID_MASTER && is_match_start == false)
		str_printf(*ptr, "%s[CHIEF]%s: %s\n", color, reset, msg);
	else if (proc->info.is_id_ok == false)
		str_printf(*ptr, "%s[CLI ?]%s: %s\n", color, reset, msg);
	else
		str_printf(*ptr, "%s[CLI %d]%s: %s\n", color, proc->id, reset, msg);
	if ((*ptr)->err != 0)
		return (str_delete(*ptr), false);
	if (proc->shared)
		cs_lock(proc, S_LOCK_PRINT);
	return (true);
}

static void	_print_end(t_proc *proc, t_str **ptr)
{
	if (proc->shared)
		cs_unlock(proc, S_LOCK_PRINT);
	*ptr = str_delete(*ptr);
}
