// BG_ functions reconstructed from the N!tmod 2.3.5 binaries.
// Included at the end of bg_public.h.

// persistant[] slots: PERS_WOLFKICK and the two above it are otherwise unused
#define PERS_GOOMBAS		13
#define PERS_BEST_SPREE		14
#define PERS_KILL_SPREE		15

// server-side values from a .weap file
typedef struct {
	qboolean	registered;
	int			weapon;
	animation_t	weapAnimations[MAX_WP_ANIMATIONS];

	char		name[MAX_QPATH];
	char		killMessage[64];
	char		killMessage2[64];
	int			classes;
	int			damage, splashDamage, splashRadius, spread;
	int			customRecoil;		// set when any recoil key is present
	int			recoilDuration;
	float		recoilYaw, recoilPitch;
	int			spreadScaleAdd, spreadScaleAddRand;
	int			limboKill, noMidclipReload;
	float		movementSpeedScale;
	int			headshotWeapon;		// these five: 0 = unset, 1 = yes, 2 = no
	int			gibbingWeapon;
	int			distanceFalloff;
	int			velocity2spread;
	int			viewchange2spread;
	int			minHeadshotDamage;
	float		headshotRatio, spreadRatio;
} bg_weaponDef_t;

extern bg_weaponDef_t	BG_Weapons[WP_NUM_WEAPONS];
extern char				bg_weaponScriptsDir[MAX_QPATH];	// "weapons" if left empty

void		BG_AdjustGoombas(playerState_t* ps, int count);
int			BG_GetStatGoombas(const playerState_t* ps);
void		BG_SetStatGoombas(playerState_t* ps, int count);
int			BG_GetStatBestSpree(const playerState_t* ps);
void		BG_SetStatBestSpree(playerState_t* ps, int count);
void		BG_AdjustKillSpree(playerState_t* ps, int count);
int			BG_GetKillSpree(const playerState_t* ps);
void		BG_SetKillSpree(playerState_t* ps, int count);

qboolean	BG_IsFile(const char* path);
qboolean	BG_IsDirectory(const char* path);
qboolean	BG_DeleteFile(const char* path);
qboolean	BG_RenameFile(const char* from, const char* to);
char*		BG_BuildFilePath(const char* dir, const char* name, const char* ext, char* out, int outSize);

const char*	BG_TeamName(int team);
const char*	BG_ClassnameForNumber_Filename(int classNum);
void		BG_ClipVelocity(const vec3_t in, const vec3_t normal, vec3_t out, float overbounce);
float		BG_GetFromTable(const float table[6], const int* skillBits, int skill);
int			BG_GetPrimaryWeaponForPlayerState(const playerState_t* ps);
bg_character_t*	BG_GetCharacterForPlayerstate(const playerState_t* ps);
qboolean	BG_StoreCampaignSave(const char* filename, cpsFile_t* file, const char* profile);

animation_t*	BG_AnimationForString(const char* string, animModelInfo_t* animModelInfo);
int				BG_AnimScriptCannedAnimation(playerState_t* ps, animModelInfo_t* animModelInfo);

qboolean	BG_RW_ParseError(int handle, const char* format, ...);
qboolean	BG_RW_ParseDefinition(int handle, bg_weaponDef_t* def, ammotable_t* ammo);
qboolean	BG_ParseWeaponConfig(const char* filename, bg_weaponDef_t* def);
qboolean	BG_RegisterWeaponFromWeaponFile(int handle, bg_weaponDef_t* def, ammotable_t* ammo, qboolean altWeapon);
qboolean	BG_RegisterWeapon(int weapon, qboolean force);
