#include "g_local.h"

void juggernog_use(edict_t* self, edict_t* other, edict_t* activator)
{


	if (!activator->client)
		return;
	if (activator->client->pers.perks & PERK_JUGG)
	{
		gi.cprintf(activator, PRINT_HIGH, "Already have purchased Juggernog\N");
		return;
	}
	if (activator->client->resp.points < JUGG_COST)
	{
		gi.cprintf(activator, PRINT_HIGH, "Need %i points \n", JUGG_COST);
		return;
	}
	activator->client->resp.points -= JUGG_COST;
	activator->client->pers.perks |= PERK_JUGG;
	activator->max_health = JUGG_MAX_HEALTH;
	activator->health = JUGG_MAX_HEALTH;
	gi.cprintf(activator, PRINT_HIGH, "You have purchased Juggernog\n");

}

void SP_Juggernog(edict_t* self)
{
	self->solid = SOLID_BBOX;
	self->movetype = MOVETYPE_NONE;
	self->use = juggernog_use;
	VectorSet(self->mins, -64, -64, 0);
	VectorSet(self->maxs, 64, 64, 128);
	self->s.modelindex = gi.modelindex("models/objects/satellite/tris.md2");

	gi.linkentity(self);

}

void Cmd_SPJugg_f(edict_t* ent)
{

	edict_t* Jugg_Machine;
	vec3_t angles;
	vec3_t dir;

	Jugg_Machine = G_Spawn();

	Jugg_Machine->classname = "machine_jugg";

	VectorCopy(ent->client->v_angle, angles);
	angles[PITCH] = 0;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, Jugg_Machine->s.origin);
	Jugg_Machine->s.origin[2] += ent->mins[2];
	SP_Juggernog(Jugg_Machine);


}