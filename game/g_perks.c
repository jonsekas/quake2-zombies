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
	self->s.effects |= EF_COLOR_SHELL;
	self->s.renderfx |= RF_SHELL_RED;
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
	Jugg_Machine->s.angles[YAW] = angles[YAW] + 180;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, Jugg_Machine->s.origin);
	Jugg_Machine->s.origin[2] += ent->mins[2];
	SP_Juggernog(Jugg_Machine);
	gi.cprintf(ent, PRINT_HIGH, "machine: %s placed at %s facing %f\n", Jugg_Machine->classname, vtos(Jugg_Machine->s.origin), Jugg_Machine->s.angles[YAW]);

}

void SP_PHD(edict_t* self)
{
	self->solid = SOLID_BBOX;
	self->movetype = MOVETYPE_NONE;
	self->use = phd_use;
	VectorSet(self->mins, -64, -64, 0);
	VectorSet(self->maxs, 64, 64, 128);
	self->s.modelindex = gi.modelindex("models/objects/satellite/tris.md2");
	self->s.effects |= EF_COLOR_SHELL;
	self->s.renderfx |= (RF_SHELL_RED | RF_SHELL_BLUE);
	gi.linkentity(self);
}

void Cmd_SPPHD_f(edict_t* ent)
{
	edict_t* PHD_Machine;
	vec3_t angles;
	vec3_t dir;

	PHD_Machine = G_Spawn();

	PHD_Machine->classname = "machine_phd";

	VectorCopy(ent->client->v_angle, angles);
	angles[PITCH] = 0;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, PHD_Machine->s.origin);
	PHD_Machine->s.origin[2] += ent->mins[2];
	SP_PHD(PHD_Machine);


}

void phd_use(edict_t* self, edict_t* other, edict_t* activator)
{


	if (!activator->client)
		return;
	if (activator->client->pers.perks & PERK_PHD)
	{
		gi.cprintf(activator, PRINT_HIGH, "Already have purchased PHD Flopper\N");
		return;
	}
	if (activator->client->resp.points < PHD_COST)
	{
		gi.cprintf(activator, PRINT_HIGH, "Need %i points \n", PHD_COST);
		return;
	}
	activator->client->resp.points -= PHD_COST;
	activator->client->pers.perks |= PERK_PHD;
	gi.cprintf(activator, PRINT_HIGH, "You have purchased PHD Flopper\n");

}

void SP_Doubletap(edict_t* self)
{
	self->solid = SOLID_BBOX;
	self->movetype = MOVETYPE_NONE;
	self->use = doubletap_use;
	VectorSet(self->mins, -64, -64, 0);
	VectorSet(self->maxs, 64, 64, 128);
	self->s.modelindex = gi.modelindex("models/objects/satellite/tris.md2");
	self->s.effects |= EF_COLOR_SHELL;
	self->s.renderfx |= RF_SHELL_DOUBLE;
	gi.linkentity(self);
}

void Cmd_SPDT_f(edict_t* ent)
{
	edict_t* Double_Tap_Machine;
	vec3_t angles;
	vec3_t dir;

	Double_Tap_Machine = G_Spawn();

	Double_Tap_Machine->classname = "machine_doubletap";

	VectorCopy(ent->client->v_angle, angles);
	angles[PITCH] = 0;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, Double_Tap_Machine->s.origin);
	Double_Tap_Machine->s.origin[2] += ent->mins[2];
	SP_Doubletap(Double_Tap_Machine);
}

void doubletap_use(edict_t* self, edict_t* other, edict_t* activator)
{
	if (!activator->client)
		return;
	if (activator->client->pers.perks & PERK_DOUBLETAP)
	{
		gi.cprintf(activator, PRINT_HIGH, "Already have purchased Double Tap\n");
		return;
	}
	if (activator->client->resp.points < DOUBLETAP_COST)
	{
		gi.cprintf(activator, PRINT_HIGH, "Need %i points \n", DOUBLETAP_COST);
		return;
	}
	activator->client->resp.points -= DOUBLETAP_COST;
	activator->client->pers.perks |= PERK_DOUBLETAP;
	gi.cprintf(activator, PRINT_HIGH, "You have purchased Double Tap\n");
}

void SP_Staminup(edict_t* self)
{
	self->solid = SOLID_BBOX;
	self->movetype = MOVETYPE_NONE;
	self->use = staminup_use;
	VectorSet(self->mins, -64, -64, 0);
	VectorSet(self->maxs, 64, 64, 128);
	self->s.modelindex = gi.modelindex("models/objects/satellite/tris.md2");
	self->s.effects |= EF_COLOR_SHELL;
	self->s.renderfx |= (RF_SHELL_GREEN | RF_SHELL_RED);
	gi.linkentity(self);
}

void Cmd_SPStaminup_f(edict_t* ent)
{
	edict_t* Staminup_Machine;
	vec3_t angles;
	vec3_t dir;

	Staminup_Machine = G_Spawn();

	Staminup_Machine->classname = "machine_staminup";

	VectorCopy(ent->client->v_angle, angles);
	angles[PITCH] = 0;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, Staminup_Machine->s.origin);
	Staminup_Machine->s.origin[2] += ent->mins[2];
	SP_Staminup(Staminup_Machine);
}

void staminup_use(edict_t* self, edict_t* other, edict_t* activator)
{
	if (!activator->client)
		return;
	if (activator->client->pers.perks & PERK_STAMINUP)
	{
		gi.cprintf(activator, PRINT_HIGH, "Already have purchased Stamin-Up\n");
		return;
	}
	if (activator->client->resp.points < STAMINUP_COST)
	{
		gi.cprintf(activator, PRINT_HIGH, "Need %i points \n", STAMINUP_COST);
		return;
	}
	activator->client->resp.points -= STAMINUP_COST;
	activator->client->pers.perks |= PERK_STAMINUP;
	gi.cprintf(activator, PRINT_HIGH, "You have purchased Stamin-Up\n");
}

void SP_Quickrevive(edict_t* self)
{
	self->solid = SOLID_BBOX;
	self->movetype = MOVETYPE_NONE;
	self->use = quickrevive_use;
	VectorSet(self->mins, -64, -64, 0);
	VectorSet(self->maxs, 64, 64, 128);
	self->s.modelindex = gi.modelindex("models/objects/satellite/tris.md2");
	self->s.effects |= EF_COLOR_SHELL;
	self->s.renderfx |= (RF_SHELL_GREEN | RF_SHELL_BLUE);
	gi.linkentity(self);
}

void Cmd_SPQuickrevive_f(edict_t* ent)
{
	edict_t* Quick_Machine;
	vec3_t angles;
	vec3_t dir;

	Quick_Machine = G_Spawn();

	Quick_Machine->classname = "machine_quickrevive";

	VectorCopy(ent->client->v_angle, angles);
	angles[PITCH] = 0;
	AngleVectors(angles, dir, NULL, NULL);
	VectorMA(ent->s.origin, 100, dir, Quick_Machine->s.origin);
	Quick_Machine->s.origin[2] += ent->mins[2];
	SP_Quickrevive(Quick_Machine);
}

void quickrevive_use(edict_t* self, edict_t* other, edict_t* activator)
{
	if (!activator->client)
		return;
	if (activator->client->pers.perks & PERK_QUICKREVIVE)
	{
		gi.cprintf(activator, PRINT_HIGH, "Already have purchased Quick Revive\n");
		return;
	}
	if (activator->client->resp.points < QUICKREVIVE_COST)
	{
		gi.cprintf(activator, PRINT_HIGH, "Need %i points \n", QUICKREVIVE_COST);
		return;
	}
	activator->client->resp.points -= QUICKREVIVE_COST;
	activator->client->pers.perks |= PERK_QUICKREVIVE;
	gi.cprintf(activator, PRINT_HIGH, "You have purchased Quick Revive\n");
}

