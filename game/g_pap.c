#include "g_local.h"

void Cmd_PAP_f(edict_t *ent)
{
	gitem_t		*weapon;
	int			points;
	int			index;

	weapon = ent->client->pers.weapon;
	points = ent->client->resp.points;
	if (!weapon)
		return;
	index = ITEM_INDEX(weapon);

	if (ent->client->pers.papped[index])
	{
		gi.cprintf(ent, PRINT_HIGH, "Already upgraded\n");
		return;
	}
	if (ent->client->resp.points < PAP_COST)
	{
		gi.cprintf(ent, PRINT_HIGH, "Need %i points \n", PAP_COST);
		return;
	}

	ent->client->resp.points -= PAP_COST;
	ent->client->pers.papped[index] = 1;
	gi.cprintf(ent, PRINT_HIGH, "%s upgraded!\n", weapon->pickup_name);
}

void SP_Pack_A_Punch(edict_t* self)
{
	self->solid = SOLID_BBOX;
	self->movetype = MOVETYPE_NONE;
	VectorSet(self->mins, -64, -64, 0);
	VectorSet(self->maxs, 64, 64, 128);
	self->s.modelindex = gi.modelindex("models/objects/satellite/tris.md2");

	gi.linkentity(self);

}

void Cmd_SPPack_f(edict_t* ent)
{
	edict_t *Pack_Machine;
	vec3_t angles;
	vec3_t dir;

	Pack_Machine = G_Spawn();

	Pack_Machine->classname = "machine_pack";

	VectorCopy(ent->client->v_angle, angles);
	angles[PITCH] = 0;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, Pack_Machine->s.origin);
	Pack_Machine->s.origin[2] += ent->mins[2];
	SP_Pack_A_Punch(Pack_Machine);


}