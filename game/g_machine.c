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