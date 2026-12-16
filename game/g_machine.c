#include "g_local.h"

edict_t* Find_Machine(edict_t* ent)
{
	edict_t* nearby = NULL;

	while ((nearby = findradius(nearby, ent->s.origin, USE_RANGE)) != NULL)
	{
		if (Q_strncasecmp(nearby->classname, "machine_", 8) != 0)
			continue;
		if (!nearby->use)
			continue;
		return nearby;
	}
	return NULL;

}

void Cmd_Buy(edict_t* ent)
{
	edict_t* machine;
	machine = Find_Machine(ent);
	if (machine)
		machine->use(machine, ent, ent);

}

typedef struct
{
	char* mapname;
	char* classname;
	vec3_t origin;
	float yaw;

} machines_t;

machines_t machines[] = {
	{ "q2dm1", "machine_quickrevive", {1375,916, 448}, 268.94},
	{ "q2dm1", "machine_jugg",{ 526,1407,768 }, 358.47 },
	{ "q2dm1", "machine_phd",{ 1578,950, 1024 }, 360 },
	{ "q2dm1", "machine_staminup",{ -75,893, 448 }, 357.379 },
	{ "q2dm1", "machine_doubletap",{ 1503, -3, 640 }, 178.03 },
	{ "q2dm1", "machine_pack",{ 250, -404, 448 }, 90 },

	{ NULL, NULL, { 0,0,0 }, 0 }
};

void Spawn_Machines(void)
{
	machines_t* m;
	edict_t* machine;

	for (m = machines; m->mapname; m++)
	{
		if (Q_stricmp(m->mapname, level.mapname) == 0 ) {
			machine = G_Spawn();
			machine->classname = m->classname;
			VectorCopy(m->origin, machine->s.origin);
			machine->s.angles[YAW] = m->yaw;
			ED_CallSpawn(machine);

		}
	}
}

typedef struct
{
	char* classname;
	char* text;
	int cost;
}prompt_t;

prompt_t prompts[] =
{
	{ "machine_quickrevive",  "Press E for Quick Revive [%i]", QUICKREVIVE_COST },
	{ "machine_jugg",  "Press E for Juggernog [%i]", JUGG_COST },
	{ "machine_phd",  "Press E for PHD Flopper [%i]", PHD_COST },
	{ "machine_staminup",  "Press E for Stamin-Up [%i]", STAMINUP_COST },
	{ "machine_doubletap",  "Press E for Doubletap [%i]", DOUBLETAP_COST },
	{ "machine_pack",  "Press E for Pack-A-Punch [%i]", PAP_COST },
	{ "machine_mysterybox",  "Press E for Mystery Box", 0 },

	{ NULL, NULL, 0 }

};

int Machine_Prompt(edict_t *machine)
{
	int slot = 0;
	 
	if (machine == NULL)
		return 0;
	for (slot = 0; prompts[slot].classname; slot++)
	{
		if (Q_stricmp(prompts[slot].classname, machine->classname) == 0)
		{
			return CS_GENERAL + slot;
		}
	}
	return 0;
}

void SetPrompts(void)
{
	int i;
	for (i = 0; prompts[i].classname; i++)
	{
		gi.configstring(CS_GENERAL + i, va(prompts[i].text, prompts[i].cost));
	}

}