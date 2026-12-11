#include "g_local.h"

static char* Powerups[] =
{
	"item_instakill",
	"item_doublepoints",
	"item_maxammo",
	"item_nuke",
	"item_deathmachine"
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

qboolean Instakill_Pickup_Powerup(edict_t* ent, edict_t* other)
{
	other->client->instakill_framenum = level.framenum + INSTA_KILL_DURATION;
	gi.sound(ent, CHAN_ITEM, gi.soundindex("items/damage.wav"), 1, ATTN_NORM, 0);
	return true;
}
qboolean Double_Points_Pickup_Powerup(edict_t* ent, edict_t* other)
{
	other->client->doublepoints_framenum = level.framenum + DOUBLE_POINTS_DURATION;
	gi.sound(ent, CHAN_ITEM, gi.soundindex("items/damage.wav"), 1, ATTN_NORM, 0);
	return true;
}
qboolean Max_Ammo_Pickup_Powerup(edict_t* ent, edict_t* other)
{
	gitem_t* item;
	int i;

	for (i = 0; i < game.num_items; i++)
	{
		item = itemlist + i;
		if (!item->pickup)
			continue;
		if (!(item->flags & IT_AMMO))
			continue;
		Add_Ammo(other, item, 1000);
	}

	gi.sound(ent, CHAN_ITEM, gi.soundindex("items/damage.wav"), 1, ATTN_NORM, 0);
	return true;
}
qboolean Nuke_Pickup_Powerup(edict_t* ent, edict_t* other)
{
	edict_t* e;
	int i;

	for (i = 1, e = g_edicts + i; i < globals.num_edicts; i++, e++)
	{
		if (!e->inuse)
			continue;
		if (!(e->svflags & SVF_MONSTER))
			continue;
		if (e->monsterinfo.aiflags & AI_GOOD_GUY)
			continue;
		if (e->health <= 0)
			continue;
		T_Damage(e, world, world, vec3_origin, e->s.origin, vec3_origin, e->health, 0, DAMAGE_NO_PROTECTION, MOD_EXPLOSIVE);
	}
	AddPoints(other, NUKE_POINTS);
	gi.sound(ent, CHAN_ITEM, gi.soundindex("items/damage.wav"), 1, ATTN_NORM, 0);
	return true;
}
qboolean Death_Machine_Pickup_Powerup(edict_t* ent, edict_t* other)
{
	if (other->client->deathmachine_framenum <= level.framenum)
	{
		other->client->deathmachine_old_weapon = other->client->pers.weapon;
		if (other->client->pers.inventory[ITEM_INDEX(FindItem("chaingun"))] == 0)
		{
			other->client->deathmachine_gave_chaingun = true;
			other->client->pers.inventory[ITEM_INDEX(FindItem("chaingun"))] = 1;
		}
		else
		{
			other->client->deathmachine_gave_chaingun = false;
		}
		if (other->client->pers.inventory[ITEM_INDEX(FindItem("bullets"))] < DEATH_MACHINE_MIN_BULLETS)
		{
			other->client->pers.inventory[ITEM_INDEX(FindItem("bullets"))] = DEATH_MACHINE_MIN_BULLETS;
		}
		Use_Weapon(other, FindItem("chaingun"));

	}

	other->client->deathmachine_framenum = level.framenum + DEATH_MACHINE_DURATION;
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

int AddPoints(edict_t* player, int points)
{
	if (!player->client)
		return 0;
	if (player->client->doublepoints_framenum > level.framenum)
	{
		points *= DOUBLE_POINTS_MULT;
	}
	player->client->resp.points += points;
	return points;
}

void Death_Machine_Check_Expire(edict_t* ent)
{
	if (ent->client->deathmachine_framenum <= level.framenum && ent->client->deathmachine_old_weapon != NULL)
	{
		if (ent->client->deathmachine_gave_chaingun)
		{
			ent->client->pers.inventory[ITEM_INDEX(FindItem("chaingun"))] = 0;
		}
		if (ent->client->deathmachine_old_weapon->ammo && ent->client->pers.inventory[ITEM_INDEX(FindItem(ent->client->deathmachine_old_weapon->ammo))] == 0)
		{
			NoAmmoWeaponChange(ent);
		}
		else
			Use_Weapon(ent, ent->client->deathmachine_old_weapon);

		ent->client->deathmachine_old_weapon = NULL;

	}
}

