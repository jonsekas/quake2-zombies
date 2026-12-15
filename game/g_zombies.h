#define POINTS_KILL 50
#define POINTS_HIT 10
#define POINTS_KILL_HEADSHOT 100
#define POINTS_HIT_HEADSHOT 20
#define USE_RANGE 95
#define PAP_COST 100
#define JUGG_COST 100
#define PHD_COST 100
#define DOUBLETAP_COST 100
#define STAMINUP_COST 100
#define QUICKREVIVE_COST 100
#define JUGG_MAX_HEALTH 125
#define MAX_HEALTH 100
#define INSTA_KILL_DURATION 300
#define DOUBLE_POINTS_DURATION 300
#define DEATH_MACHINE_DURATION 300
#define POWERUP_DROP_CHANCE 1.0
#define POWERUP_LIFTIME 30
#define PAP_DAMAGE_MULT 2.5
#define DOUBLETAP_DAMAGE_MULT 2
#define DOUBLE_POINTS_MULT 2
#define NUKE_POINTS 400
#define DEATH_MACHINE_MIN_BULLETS 3
#define STAMINUP_GRAV_MULT 0.3
#define QUICK_REVIVE_INVINCIBLE_TIME 50
#define AK_H_SPREAD 200
#define AK_V_SPREAD 400
#define AK_READY 22
#define PISTOL_H_SPREAD 50
#define PISTOL_V_SPREAD 100
#define THUNDERGUN_RANGE 300
#define THUNDERGUN_CONE 0.87
#define APOTHICON_SERVANT_LIFETIME 5
#define APOTHICON_VORTEX_RANGE 200
#define APOTHICON_PULL_VELOCITY 450
#define APOTHICON_VORTEX_KILL_RADIUS 55
#define GUN_LIMIT 2
#define MYSTERYBOX_LIFTIME 30


#define PERK_JUGG 1
#define PERK_PHD  2
#define PERK_DOUBLETAP 4
#define PERK_STAMINUP 8
#define PERK_QUICKREVIVE 16

#define QUICK_SHOT 17
#define PUMP_FASTER 13
#define WM_FASTER 14

#define STAT_PROMPT 18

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

void Cmd_SPPHD_f(edict_t* ent);

void SP_PHD(edict_t* self);

void phd_use(edict_t* self, edict_t* other, edict_t* activator);

void SP_Doubletap(edict_t* self);

void Cmd_SPDT_f(edict_t* ent);

void doubletap_use(edict_t* self, edict_t* other, edict_t* activator);

void SP_Staminup(edict_t* self);

void Cmd_SPStaminup_f(edict_t* ent);

void staminup_use(edict_t* self, edict_t* other, edict_t* activator);

void SP_Quickrevive(edict_t* self);

void Cmd_SPQuickrevive_f(edict_t* ent);

void quickrevive_use(edict_t* self, edict_t* other, edict_t* activator);

void ED_CallSpawn(edict_t* ent);

void Spawn_Machines(void);

void MysteryBox_Use(edict_t* self, edict_t* other, edict_t* activator);

void Drop_MysteryBox(edict_t* from);

void SetPrompts(void);

edict_t* Find_Machine(edict_t* ent);

int Machine_Prompt(edict_t* machine);