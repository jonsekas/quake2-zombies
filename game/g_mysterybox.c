#include "g_local.h"

static char* Box_Weapons[] =
{
	"Shotgun",
	"Super Shotgun",
	"Machinegun",
	"Grenade Launcher",
	"Rocket Launcher",
	"HyperBlaster",
	"Raygun",
	"Railgun",
	"BFG10K"
};

void MysteryBox_Use(edict_t* self, edict_t* other, edict_t* activator)
{
	int count;
	gitem_t* card;
	edict_t* it_ent;

	count = (int)(sizeof(Box_Weapons) / sizeof(Box_Weapons[0]));

	do
	{
		card = FindItem(Box_Weapons[rand() % count]);
	} while (card && activator->client->pers.inventory[ITEM_INDEX(card)]);
	if (!card)
	{
		gi.cprintf(activator, PRINT_HIGH, "bad gun name \n");
		return;
	}
	it_ent = G_Spawn();
	it_ent->classname = card->classname;
	SpawnItem(it_ent, card);
	Touch_Item(it_ent, activator, NULL, NULL);
	if (it_ent->inuse)
	{
		G_FreeEdict(it_ent);
		gi.cprintf(activator, PRINT_HIGH, "You cannot take the box now\n");
		return;
	}

	gi.cprintf(activator, PRINT_HIGH, "You got the %s\n", card->pickup_name);

	G_FreeEdict(self);
}

void Drop_MysteryBox(edict_t* from)
{
	gitem_t* item;
	edict_t* dropped;


	item = FindItemByClassname("machine_mysterybox");
	if (item == NULL)
	{
		gi.dprintf("%s not found\n", "machine_mysterybox");
		return;
	}
	dropped = Drop_Item(from, item);
	dropped->use = MysteryBox_Use;
	dropped->think = G_FreeEdict;
	dropped->nextthink = level.time + MYSTERYBOX_LIFTIME;
}

qboolean Roll_MysteryBox(edict_t* targ)
{
	if (random() > MYSTERY_BOX_CHANCE)
		return false;
	Drop_MysteryBox(targ);
	return true;

}