/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   backend.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alerusso42 <alerusso42@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 12:22:05 by alerusso          #+#    #+#             */
/*   Updated: 2026/12/16 15:44:30 by alerusso42       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
//SECTION - includes
#include "lem-ipc.h"
#include <signal.h>
//SECTION - defines

//SECTION - timers

enum e_b_timer
{
	TIMB_ID_WAIT,//time clients wait to receive their ID
	TIMB_MATCHMAKING,//use to test stuff
	TIMB_BFS,//triggers bfs search
	TIMB_MOVE,//triggers movement
	TIMB_MOVE_STUN,//timeout for stun effect
	TIMB_CLIENT_CHECK,//used to check the client is alone
	TIMB_TEST,//use to test stuff
	TIMB_NUM
};

//SECTION - data structures

typedef struct s_backend		t_B;
typedef struct s_matchmaking	t_matchmaking;

extern volatile int	global_sigint;

struct s_matchmaking
{
	int		teams_size[INFO_TEAM_NUM];
	t_list	*players;//t_player list
	int		size;
	bool	start;
};

struct s_backend
{
	t_timer		timers[TIMB_NUM];//used to manage time events
	t_grid		*map_bfs;//backend map copy used for bfs
	t_match		*match;//ptr to shared memory
	t_grid		*map;//⚠️NEEDS s_map sem. ptr to shared memory
	t_player	*players;//⚠️NEEDS s_player sem. ptr to shared memory
	t_player	*p_self;//⚠️NEEDS s_player sem. ptr to process player
	t_player	*p_target;//⚠️NEEDS s_player sem. ptr to target player (ai only)
	t_list		*players_start_info;//list from matchmaking
	t_proc		*proc;//process data
	uint8_t		*arr_id;//used by master to manage new client ids
	int32_t		id_player;
	int			bfs_distance;
	int8_t		corner_update;//marks that a kart corner needs update
	uint8_t		move_dir:4;//local copy of player_self::move_dir
	uint8_t		power_on:1;
	uint8_t		timeout_matchmaking:1;
};

enum e_backend
{
	ID_FREE = 0,	
	ID_TAKEN = 1,	
	ID_LAST = 2,
	WAIT_MATCHMAKING = 500000,
	WAIT_GAME = (int)GAME_SPEED,
	BFS_WALL = 0,
	BFS_FLOOR = 1,
	BFS_VISIT = 2,
	BFS_START = 3,
	BFS_TARGET = 4,
	BFS_PATH = INT_MAX,
	BFS_INVALID = INT_MAX - 1,
	BFS_NEAR = 7//distance from which bfs is triggered with every step
};

//SECTION - functions

void	B_sigint(int sig);
void	B_sigsegv(int sig);
void	B_stop(t_B *backend);
void	B_warning(t_B *back, const char *err);
void	B_error(t_B *backend, const char *err);
void	B_timer_start(t_B *back);
void	B_id_reserve(t_B *back, t_msg *msg);
void	B_id_release(t_B *back, t_msg *msg);
void	B_id_ban(t_B *back);
void	B_id_wait(t_B *back);
void	B_id_player(t_B *back);
void	B_matchmaking(t_B *back);
void	B_setup_game(t_B *back);
void	B_game_loop(t_B *back);
void	B_game_msg(t_B *back);
void	B_kart_move(t_B *back);
void	B_kart_pos_update(t_B *back, int coord1, int coord2);
void	B_kart_death_check(t_B *back, int coord);
void	B_kart_push(t_B *back, int coord);
void	B_kart_danger_update(t_B *back, t_player *player, bool delete);
bool	B_ai_target(t_B *back);
bool	B_pathfinding(t_B *back);
void	debug_drawBfs(t_B *back);
void	debug_drawDanger(t_B *back, int team);