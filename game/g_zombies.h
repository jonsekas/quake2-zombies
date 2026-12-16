#define POINTS_KILL 50
#define POINTS_HIT 10
#define POINTS_KILL_HEADSHOT 100
#define POINTS_HIT_HEADSHOT 20
#define USE_RANGE 95
#define PAP_COST 5000
#define JUGG_COST 2500
#define PHD_COST 3000
#define DOUBLETAP_COST 2000
#define STAMINUP_COST 2000
#define QUICKREVIVE_COST 1500
#define JUGG_MAX_HEALTH 125
#define MAX_HEALTH 100
#define INSTA_KILL_DURATION 300
#define DOUBLE_POINTS_DURATION 300
#define DEATH_MACHINE_DURATION 300
#define POWERUP_DROP_CHANCE 0.25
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
#define APOTHICON_VORTEX_KILL_RADIUS 60
#define GUN_LIMIT 2
#define MYSTERYBOX_LIFTIME 30
#define MYSTERY_BOX_CHANCE 0.15


#define PERK_JUGG 1
#define PERK_PHD  2
#define PERK_DOUBLETAP 4
#define PERK_STAMINUP 8
#define PERK_QUICKREVIVE 16

#define QUICK_SHOT 17
#define PUMP_FASTER 13
#define WM_FASTER 14

#define STAT_PROMPT 18
#define STAT_ROUND 19
#define STAT_POINTS 20
#define GUN_NAME_SLOT (CS_GENERAL + 16)
#define PACKED_NAME_SLOT (CS_GENERAL + 32)
#define STAT_GUN_NAME 21
#define STAT_PERK_JUGG 22
#define STAT_PERK_QUICK 23
#define STAT_PERK_DT 24
#define STAT_PERK_ST 25
#define STAT_PERK_PHD 26


#define ZOMBIES_ROUND_ONE 6
#define ZOMBIES_ADD_PER_ROUND 2
#define TIME_BETWEEN_SPAWN 2
#define MAX_ALIVE_ZOMBIES 10
#define BREAK_TIME 5
#define BREAK_TIME_ROUND_ONE 5
#define ZOMBIE_LOST_TIME 15
#define ZOMBIE_HEALTH_ROUND_ONE 100
#define ZOMBIE_HEALTH_PER_ROUND 50

#define SCREEN_INTRO 1
#define SCREEN_HELP 2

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

void CountSpots(edict_t* ent);

edict_t* Random_Spot(edict_t* player);

qboolean Spawn_Zombie(void);

void Zombie_Start(edict_t* self);

void walkmonster_start_go(edict_t *self);

edict_t* Get_Player(void);

int Count_Zombies(void);

void Round_Think(void);

void Rescue_Zombies(void);

qboolean Roll_MysteryBox(edict_t* targ);

void SetGunNames(void);

void Send_Layout(edict_t* ent, char* layout);

void Show_Intro(edict_t* ent);

void Show_Help(edict_t* ent);

extern cvar_t* zombie_mindist;
extern cvar_t* zombie_maxdist;
extern cvar_t* zombie_maxheight;