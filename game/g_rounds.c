#include "g_local.h"

cvar_t* zombie_mindist;
cvar_t* zombie_maxdist;
cvar_t* zombie_maxheight;

void CountSpots(edict_t* ent)
{
	edict_t* spawn = NULL;
	int count = 0;

	while ((spawn = G_Find(spawn, FOFS(classname), "info_player_deathmatch")) != NULL)
	{
		count++;
		gi.cprintf(ent, PRINT_HIGH, "This spots position is %s\n", vtos(spawn->s.origin));
	}
	gi.cprintf(ent, PRINT_HIGH, "spots: %i\n", count);

}

edict_t* Random_Spot(edict_t* player)
{
	edict_t* spawn = NULL;
	int count = 0;
	int pick;
	int index = 0;
	vec3_t diff;
	float dist;
	float height;
	vec3_t test_position;
	vec3_t box_min = { -16, -16, -24 };
	vec3_t box_max = {16, 16, 32};
	trace_t result;



	while ((spawn = G_Find(spawn, FOFS(classname), "info_player_deathmatch")) != NULL)
	{
		VectorSubtract(spawn->s.origin, player->s.origin, diff);
		dist = VectorLength(diff);
		height = fabs(diff[2]);
		if (dist < zombie_mindist->value || dist > zombie_maxdist->value )
			continue;
		if (height > zombie_maxheight->value)
			continue;
		VectorCopy(spawn->s.origin, test_position);
		test_position[2] += 10;
		result = gi.trace(test_position, box_min, box_max, test_position, NULL, MASK_MONSTERSOLID);
		if (result.startsolid)
			continue;
		count++;
	}
	if (count == 0)
	{
		return NULL;
	}
	pick = rand() % count;
	while ((spawn = G_Find(spawn, FOFS(classname), "info_player_deathmatch")) != NULL)
	{
		VectorSubtract(spawn->s.origin, player->s.origin, diff);
		dist = VectorLength(diff);
		height = fabs(diff[2]);
		if (dist < zombie_mindist->value || dist > zombie_maxdist->value)
			continue;
		if (height > zombie_maxheight->value)
			continue;
		VectorCopy(spawn->s.origin, test_position);
		test_position[2] += 10;
		result = gi.trace(test_position, box_min, box_max, test_position, NULL, MASK_MONSTERSOLID);
		if (result.startsolid)
			continue;
		if (index == pick)
			return spawn;
		index++;
	}
	return NULL;

}

edict_t* Get_Player(void)
{
	edict_t* player;
	player = g_edicts + 1;
	if (!player->inuse)
		return NULL;
	if (!player->client)
		return NULL;
	if (player->health <= 0)
		return NULL;
	return player;
}

void Zombie_Start(edict_t* self)
{
	walkmonster_start_go(self);
	edict_t* player;
	player = Get_Player();
	if (player == NULL)
		return;
	self->enemy = player;
	FoundTarget(self);
}

int Count_Zombies(void)
{
	edict_t* zombie = NULL;
	int count = 0;
	while ((zombie = G_Find(zombie, FOFS(classname), "monster_berserk")) != NULL)
	{
		if (zombie->health <= 0)
			continue;
		count++;
	}
	return count;
}

qboolean Spawn_Zombie(void)
{
	edict_t* spot;
	edict_t* zombie;
	edict_t* player;
	
	player = Get_Player();
	if (player == NULL)
		return false;
	spot = Random_Spot(player);
	if (!spot)
		return false;
	zombie = G_Spawn();
	zombie->last_time_player_seen = level.time;
	zombie->classname = "monster_berserk";
	VectorCopy(spot->s.origin, zombie->s.origin);
	zombie->s.angles[YAW] = spot->s.angles[YAW];
	zombie->s.origin[2] += 10;
	ED_CallSpawn(zombie);
	zombie->health = (level.cur_round - 1) * ZOMBIE_HEALTH_PER_ROUND + ZOMBIE_HEALTH_ROUND_ONE;
	zombie->max_health = zombie->health;
	zombie->think = Zombie_Start;
	return true;

}

void Rescue_Zombies(void)
{
	edict_t* zombie = NULL;
	edict_t* player;

	player = Get_Player();
	if (player == NULL)
		return;
	while ((zombie = G_Find(zombie, FOFS(classname), "monster_berserk")) != NULL)
	{
		if (zombie->health <= 0)
			continue;
		if (visible(zombie, player))
		{
			zombie->last_time_player_seen = level.time;
			continue;
		}
		if (level.time - zombie->last_time_player_seen > ZOMBIE_LOST_TIME)
		{
			level.zombies_to_spawn++;
			G_FreeEdict(zombie);
		}
	}


}

void Round_Think(void)
{
	int zombies_alive;

	if (!level.is_round_active)
	{
		if (level.time < level.break_end)
			return;
		level.cur_round++;
		level.zombies_to_spawn = (level.cur_round - 1) * ZOMBIES_ADD_PER_ROUND + ZOMBIES_ROUND_ONE;
		level.is_round_active = true;
		level.next_zombie_spawn = level.time;
		gi.bprintf(PRINT_HIGH, "Round %i\n", level.cur_round);
		return;
	}
	Rescue_Zombies();
	zombies_alive = Count_Zombies();
	if (level.zombies_to_spawn == 0 && zombies_alive == 0)
	{
		level.is_round_active = false;
		level.break_end = level.time + BREAK_TIME;
		gi.bprintf(PRINT_HIGH, "Round %i complete\n", level.cur_round);
		return;
	}
	if (level.zombies_to_spawn > 0 && level.time >= level.next_zombie_spawn && zombies_alive < MAX_ALIVE_ZOMBIES)
	{
		if (Spawn_Zombie())
		{
			level.zombies_to_spawn--;
		}
		level.next_zombie_spawn = level.time + TIME_BETWEEN_SPAWN;

	}
}