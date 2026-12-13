#include "g_local.h"

void Cmd_Buy(edict_t* ent)
{
	edict_t* nearby = NULL;

	while ((nearby = findradius(nearby, ent->s.origin, USE_RANGE)) != NULL)
	{
		if (Q_strncasecmp(nearby->classname, "machine_", 8) != 0)
			continue;
		if (!nearby->use)
			continue;
		nearby->use(nearby, ent, ent);
		return;

	}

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
	{ "q2dm1", "machine_staminup",{ -75,815, 448 }, 357.379 },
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

