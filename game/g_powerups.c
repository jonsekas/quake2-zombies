#include "g_local.h"

static char* Powerups[] =
{
	"item_instakill"
};

static int powerup_index = 0;




qboolean isInstakill(edict_t* targ, edict_t* attacker)
{
	if (!attacker->client)
		return false;
	if (!(targ->svflags & SVF_MONSTER))
		return false;
	if (targ->monsterinfo.aiflags & AI_GOOD_GUY)
		return false;
	if (targ->health <= 0)
		return false;
	return attacker->client->instakill_framenum > level.framenum;

}

qboolean Zombies_Pickup_Powerup(edict_t* ent, edict_t* other)
{
	other->client->instakill_framenum = level.framenum + INSTA_KILL_DURATION;
	gi.sound(ent, CHAN_ITEM, gi.soundindex("items/damage.wav"), 1, ATTN_NORM, 0);
	return true;
}

void Drop_Powerup(edict_t* targ)
{
	char* powerup_name;
	gitem_t* item;
	edict_t* dropped;

	if (random() > POWERUP_DROP_CHANCE)
	{
		return;
	}
	powerup_name = Powerups[powerup_index];
	powerup_index++;
	if (powerup_index >= (int)(sizeof(Powerups) / sizeof(Powerups[0])))
	{
		powerup_index = 0;
	}
	item = FindItemByClassname(powerup_name);
	if (item == NULL)
	{
		gi.dprintf("Unknown powerup: %s\n", powerup_name);
		return;
	}
	dropped = Drop_Item(targ, item);
	dropped->think = G_FreeEdict;
	dropped->nextthink = level.time + POWERUP_LIFTIME;
}





