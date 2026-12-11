#define POINTS_KILL 50
#define POINTS_HIT 10
#define POINTS_KILL_HEADSHOT 100
#define POINTS_HIT_HEADSHOT 20
#define USE_RANGE 95
#define PAP_COST 100
#define JUGG_COST 100
#define JUGG_MAX_HEALTH 125
#define INSTA_KILL_DURATION 300
#define DOUBLE_POINTS_DURATION 300
#define DEATH_MACHINE_DURATION 300
#define POWERUP_DROP_CHANCE 1.0
#define POWERUP_LIFTIME 30
#define PAP_DAMAGE_MULT 2.5
#define DOUBLE_POINTS_MULT 2
#define NUKE_POINTS 400
#define DEATH_MACHINE_MIN_BULLETS 3


#define PERK_JUGG 1

void Cmd_PAP_f(edict_t* ent);

void Cmd_SPPack_f(edict_t* ent);

void Cmd_Buy(edict_t* ent);

void Cmd_SPJugg_f(edict_t* ent);

void SP_Juggernog(edict_t* self);

qboolean isInstakill(edict_t* targ, edict_t* attacker);

qboolean Instakill_Pickup_Powerup(edict_t* ent, edict_t* other);

qboolean Double_Points_Pickup_Powerup(edict_t* ent, edict_t* other);

qboolean Max_Ammo_Pickup_Powerup(edict_t* ent, edict_t* other);

qboolean Nuke_Pickup_Powerup(edict_t* ent, edict_t* other);

qboolean Death_Machine_Pickup_Powerup(edict_t* ent, edict_t* other);

void Drop_Powerup(edict_t* targ);

int AddPoints(edict_t* player, int points);

void Use_Weapon(edict_t *ent, gitem_t *inv);

void Death_Machine_Check_Expire(edict_t* ent);

void NoAmmoWeaponChange(edict_t* ent);