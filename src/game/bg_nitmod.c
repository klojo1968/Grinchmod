// BG_ functions reconstructed from the N!tmod 2.3.5 binaries (compiled into qagame and cgame)
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#ifdef _WIN32
#include <io.h>
#define unlink _unlink
#else
#include <unistd.h>
#endif

#include "q_shared.h"
#include "bg_public.h"

extern int trap_FS_FOpenFile(const char* qpath, fileHandle_t* f, fsMode_t mode);
extern void trap_FS_Read(void* buffer, int len, fileHandle_t f);
extern int trap_FS_Write(const void* buffer, int len, fileHandle_t f);
extern void trap_FS_FCloseFile(fileHandle_t f);

bg_weaponDef_t	BG_Weapons[WP_NUM_WEAPONS];
char			bg_weaponScriptsDir[MAX_QPATH];

// ---- per-player counters -------------------------------------------------

void BG_AdjustGoombas(playerState_t* ps, int count) {
	if (ps) {
		ps->persistant[PERS_GOOMBAS] += count;
	}
}

int BG_GetStatGoombas(const playerState_t* ps) {
	return ps ? ps->persistant[PERS_GOOMBAS] : 0;
}

void BG_SetStatGoombas(playerState_t* ps, int count) {
	ps->persistant[PERS_GOOMBAS] = count;
}

int BG_GetStatBestSpree(const playerState_t* ps) {
	return ps ? ps->persistant[PERS_BEST_SPREE] : 0;
}

void BG_SetStatBestSpree(playerState_t* ps, int count) {
	ps->persistant[PERS_BEST_SPREE] = count;
}

void BG_AdjustKillSpree(playerState_t* ps, int count) {
	ps->persistant[PERS_KILL_SPREE] += count;
}

int BG_GetKillSpree(const playerState_t* ps) {
	return ps ? ps->persistant[PERS_KILL_SPREE] : 0;
}

void BG_SetKillSpree(playerState_t* ps, int count) {
	ps->persistant[PERS_KILL_SPREE] = count;
}

// ---- host file system (real paths, not the game's virtual file system) ----

qboolean BG_IsFile(const char* path) {
	struct stat st;
	return stat(path, &st) != -1 && (st.st_mode & S_IFMT) != S_IFDIR;
}

qboolean BG_IsDirectory(const char* path) {
	struct stat st;
	return stat(path, &st) != -1 && (st.st_mode & S_IFMT) == S_IFDIR;
}

qboolean BG_DeleteFile(const char* path) {
	return unlink(path) != -1;
}

qboolean BG_RenameFile(const char* from, const char* to) {
	return rename(from, to) == 0;
}

char* BG_BuildFilePath(const char* dir, const char* name, const char* ext, char* out, int outSize) {
	int len = strlen(dir);

	out[0] = '\0';
	Q_strcat(out, outSize, dir);
	if (len && dir[len - 1] != '/' && dir[len - 1] != '\\') {
		Q_strcat(out, outSize, "/");
	}
	Q_strcat(out, outSize, name);
	Q_strcat(out, outSize, ext);
	return out;
}

// ---- small helpers --------------------------------------------------------

const char* BG_TeamName(int team) {
	switch (team) {
	case TEAM_AXIS:			return "axis";
	case TEAM_ALLIES:		return "allies";
	case TEAM_SPECTATOR:	return "spectator";
	default:				return "";
	}
}

const char* BG_ClassnameForNumber_Filename(int classNum) {
	switch (classNum) {
	case PC_SOLDIER:	return "Soldier";
	case PC_MEDIC:		return "Medic";
	case PC_ENGINEER:	return "Engineer";
	case PC_FIELDOPS:	return "Fieldops";
	case PC_COVERTOPS:	return "Covertops";
	default:			return "ERROR";
	}
}

void BG_ClipVelocity(const vec3_t in, const vec3_t normal, vec3_t out, float overbounce) {
	float backoff = DotProduct(in, normal);
	int i;

	if (backoff < 0) {
		backoff *= overbounce;
	}
	else {
		backoff /= overbounce;
	}
	for (i = 0; i < 3; i++) {
		out[i] = in[i] - normal[i] * backoff;
	}
}

// table[0] is the base value; table[n] replaces it if it differs from table[n-1]
// and bit n of skillBits[skill] is set. skillBits holds bit masks, not levels.
float BG_GetFromTable(const float table[6], const int* skillBits, int skill) {
	float value = table[0];
	int i;

	for (i = 1; i < 6; i++) {
		if (table[i] != table[i - 1] && (skillBits[skill] & (1 << i))) {
			value = table[i];
		}
	}
	return value;
}

int BG_GetPrimaryWeaponForPlayerState(const playerState_t* ps) {
	static const int primaries[] = {
		WP_PANZERFAUST, WP_MOBILE_MG42, WP_MORTAR, WP_FLAMETHROWER, WP_K43, WP_GARAND,
		WP_CARBINE, WP_KAR98, WP_FG42, WP_STEN, WP_MP40, WP_THOMPSON
	};
	int i;

	for (i = 0; i < (int)(sizeof(primaries) / sizeof(primaries[0])); i++) {
		if (COM_BitCheck((int*)ps->weapons, primaries[i])) {
			return primaries[i];
		}
	}
	return WP_NONE;
}

bg_character_t* BG_GetCharacterForPlayerstate(const playerState_t* ps) {
	return BG_GetCharacter(ps->persistant[PERS_TEAM], ps->stats[STAT_PLAYER_CLASS]);
}

// writes the format read by BG_LoadCampaignSave
qboolean BG_StoreCampaignSave(const char* filename, cpsFile_t* file, const char* profile) {
	fileHandle_t f;
	const char* ch;
	long hash = 0;
	int i, j;

	if (trap_FS_FOpenFile(filename, &f, FS_WRITE) < 0) {
		return qfalse;
	}

	file->header.ident = CPS_IDENT;
	file->header.version = CPS_VERSION;
	trap_FS_Write(&file->header.ident, sizeof(int), f);
	trap_FS_Write(&file->header.version, 1, f);
	trap_FS_Write(&file->header.numCampaigns, sizeof(int), f);

	for (ch = profile; *ch; ch++) {
		hash += (long)(tolower(*ch)) * ((ch - profile) + 119);
	}
	file->header.profileHash = hash;
	trap_FS_Write(&file->header.profileHash, sizeof(int), f);

	for (i = 0; i < file->header.numCampaigns; i++) {
		cpsCampaign_t* c = &file->campaigns[i];

		trap_FS_Write(&c->shortnameHash, sizeof(int), f);
		trap_FS_Write(&c->progress, sizeof(int), f);
		for (j = 0; j < c->progress; j++) {
			trap_FS_Write(&c->maps[j].mapnameHash, sizeof(int), f);
		}
	}

	trap_FS_FCloseFile(f);
	return qtrue;
}

// ---- .weap files ----------------------------------------------------------

qboolean BG_RW_ParseError(int handle, const char* format, ...) {
	static char string[4096];
	char filename[128];
	int line = 0;
	va_list argptr;

	va_start(argptr, format);
	Q_vsnprintf(string, sizeof(string), format, argptr);
	va_end(argptr);

	filename[0] = '\0';
	trap_PC_SourceFileAndLine(handle, filename, &line);
	Com_Printf("^1ERROR: %s, line %d: %s\n", filename, line, string);
	trap_PC_FreeSource(handle);
	return qfalse;
}

// consumes the rest of a block whose '{' has already been read
static void BG_RW_SkipBlock(int handle) {
	pc_token_t token;
	int depth = 1;

	while (depth && trap_PC_ReadToken(handle, &token)) {
		if (!strcmp(token.string, "{")) {
			depth++;
		}
		else if (!strcmp(token.string, "}")) {
			depth--;
		}
	}
}

typedef enum { RW_INT, RW_FLOAT, RW_STRING, RW_YESNO, RW_FLAG } rwType_t;

typedef struct {
	const char* name;
	rwType_t	type;
	void*		out;
	int			size;
	qboolean	recoil;
} rwKey_t;

// parses a weaponDef block, the '{' has already been read
qboolean BG_RW_ParseDefinition(int handle, bg_weaponDef_t* def, ammotable_t* ammo) {
	const rwKey_t keys[] = {
		{ "name",				RW_STRING,	def->name,					sizeof(def->name) },
		{ "damage",				RW_INT,		&def->damage },
		{ "splashdamage",		RW_INT,		&def->splashDamage },
		{ "splashdamage_radius",RW_INT,		&def->splashRadius },
		{ "spread",				RW_INT,		&def->spread },
		{ "coolRate",			RW_INT,		&ammo->coolRate },
		{ "defaultStartingAmmo",RW_INT,		&ammo->defaultStartingAmmo },
		{ "defaultStartingClip",RW_INT,		&ammo->defaultStartingClip },
		{ "fireDelayTime",		RW_INT,		&ammo->fireDelayTime },
		{ "maxammo",			RW_INT,		&ammo->maxammo },
		{ "maxclip",			RW_INT,		&ammo->maxclip },
		{ "maxHeat",			RW_INT,		&ammo->maxHeat },
		{ "nextShotTime",		RW_INT,		&ammo->nextShotTime },
		{ "reloadTime",			RW_INT,		&ammo->reloadTime },
		{ "SpreadScaleAdd",		RW_INT,		&def->spreadScaleAdd },
		{ "SpreadScaleAddRand",	RW_INT,		&def->spreadScaleAddRand },
		{ "recoilDuration",		RW_INT,		&def->recoilDuration,		0, qtrue },
		{ "recoilYaw",			RW_FLOAT,	&def->recoilYaw,			0, qtrue },
		{ "recoilPitch",		RW_FLOAT,	&def->recoilPitch,			0, qtrue },
		{ "limboKill",			RW_FLAG,	&def->limboKill },
		{ "noMidclipReload",	RW_FLAG,	&def->noMidclipReload },
		{ "KillMessage",		RW_STRING,	def->killMessage,			sizeof(def->killMessage) },
		{ "KillMessage2",		RW_STRING,	def->killMessage2,			sizeof(def->killMessage2) },
		{ "HeadshotWeapon",		RW_YESNO,	&def->headshotWeapon },
		{ "DistanceFalloff",	RW_YESNO,	&def->distanceFalloff },
		{ "GibbingWeapon",		RW_YESNO,	&def->gibbingWeapon },
		{ "movementSpeedScale",	RW_FLOAT,	&def->movementSpeedScale },
		{ "minHeadshotDamage",	RW_INT,		&def->minHeadshotDamage },
		{ "spreadRatio",		RW_FLOAT,	&def->spreadRatio },
		{ "HeadshotRatio",		RW_FLOAT,	&def->headshotRatio },
		{ "velocity2spread",	RW_YESNO,	&def->velocity2spread },
		{ "viewchange2spread",	RW_YESNO,	&def->viewchange2spread },
		{ "classes",			RW_INT,		&def->classes },
	};
	pc_token_t token;
	char answer[64];
	int i;

	while (trap_PC_ReadToken(handle, &token)) {
		if (!strcmp(token.string, "}")) {
			return qtrue;
		}
		if (!strcmp(token.string, "{")) {
			BG_RW_SkipBlock(handle);
			continue;
		}

		for (i = 0; i < (int)(sizeof(keys) / sizeof(keys[0])); i++) {
			const rwKey_t* k = &keys[i];
			qboolean ok = qtrue;

			if (strcmp(token.string, k->name)) {
				continue;
			}
			switch (k->type) {
			case RW_INT:	ok = PC_Int_Parse(handle, (int*)k->out); break;
			case RW_FLOAT:	ok = PC_Float_Parse(handle, (float*)k->out); break;
			case RW_STRING:	ok = PC_String_ParseNoAlloc(handle, (char*)k->out, k->size); break;
			case RW_FLAG:	*(int*)k->out = 1; break;
			case RW_YESNO:
				ok = PC_String_ParseNoAlloc(handle, answer, sizeof(answer));
				if (ok) {
					*(int*)k->out = !strcmp(answer, "yes") ? 1 : !strcmp(answer, "no") ? 2 : 0;
					if (!*(int*)k->out) {
						Com_Printf("expected yes/no \n");
					}
				}
				break;
			}
			if (!ok) {
				return BG_RW_ParseError(handle, "%s needs a value", k->name);
			}
			if (k->recoil) {
				def->customRecoil = 1;
			}
			break;
		}
	}
	return qfalse;
}

// animation frame table named by "weaponConfig" (same format the client reads)
qboolean BG_ParseWeaponConfig(const char* filename, bg_weaponDef_t* def) {
	char text[20000];
	char* text_p, * prev, * token;
	fileHandle_t f;
	qboolean newfmt = qfalse;
	int len, i;

	len = trap_FS_FOpenFile(filename, &f, FS_READ);
	if (len <= 0) {
		return qfalse;
	}
	if (len >= (int)sizeof(text) - 1) {
		Com_Printf("File %s too long\n", filename);
		trap_FS_FCloseFile(f);
		return qfalse;
	}
	trap_FS_Read(text, len, f);
	text[len] = '\0';
	trap_FS_FCloseFile(f);
	text_p = text;

	// optional keywords before the first number
	while (1) {
		prev = text_p;
		token = COM_Parse(&text_p);
		if (!token[0]) {
			break;
		}
		if (!Q_stricmp(token, "newfmt")) {
			newfmt = qtrue;
			continue;
		}
		if (token[0] >= '0' && token[0] <= '9') {
			text_p = prev;
			break;
		}
		Com_Printf("unknown token in weapon cfg '%s' is %s\n", token, filename);
	}

	for (i = 0; i < MAX_WP_ANIMATIONS; i++) {
		animation_t* anim = &def->weapAnimations[i];
		int value[7], n, count = newfmt ? 7 : 4;
		float fps = 1;

		for (n = 0; n < count; n++) {
			token = COM_Parse(&text_p);
			if (!token[0]) {
				break;
			}
			if (n == 2) {
				fps = atof(token);
			}
			else {
				value[n] = atoi(token);
			}
		}
		if (n == 0) {
			break;
		}
		if (n < count) {
			i = 0;	// truncated
			break;
		}
		if (fps == 0) {
			fps = 1;
		}

		anim->firstFrame = value[0];
		anim->numFrames = value[1];
		anim->frameLerp = anim->initialLerp = 1000 / fps;
		anim->loopFrames = value[3] > value[1] ? value[1] : value[3] < 0 ? 0 : value[3];
		anim->moveSpeed = 0;
		if (newfmt) {
			// barrel anim bits, animated weapon (bit 7 = W_MAX_PARTS), barrel hide bits
			anim->moveSpeed = value[4] | (value[5] ? (1 << 7) : 0) | (value[6] << 8);
		}
	}

	if (i == 0) {
		Com_Printf("Error parsing weapon animation file: %s", filename);
		return qfalse;
	}
	return qtrue;
}

qboolean BG_RegisterWeaponFromWeaponFile(int handle, bg_weaponDef_t* def, ammotable_t* ammo, qboolean altWeapon) {
	pc_token_t token;
	char path[MAX_QPATH];

	if (!handle) {
		return qfalse;
	}
	if (!trap_PC_ReadToken(handle, &token) || strcmp(token.string, "weaponDef")) {
		return BG_RW_ParseError(handle, "expected 'weaponDef'");
	}
	if (!trap_PC_ReadToken(handle, &token) || strcmp(token.string, "{")) {
		trap_PC_FreeSource(handle);
		return qfalse;
	}

	while (trap_PC_ReadToken(handle, &token) && strcmp(token.string, "}")) {
		if (!strcmp(token.string, "client")) {
			int depth;

			if (!trap_PC_ReadToken(handle, &token) || strcmp(token.string, "{")) {
				continue;
			}
			// only weaponConfig matters here
			for (depth = 1; depth && trap_PC_ReadToken(handle, &token); ) {
				if (!strcmp(token.string, "{")) {
					depth++;
				}
				else if (!strcmp(token.string, "}")) {
					depth--;
				}
				else if (!strcmp(token.string, "weaponConfig")) {
					if (!PC_String_ParseNoAlloc(handle, path, sizeof(path))) {
						return BG_RW_ParseError(handle, "missing weaponConfig string!!!");
					}
					if (!BG_ParseWeaponConfig(path, def)) {
						return BG_RW_ParseError(handle, "error in weaponConfig!!!");
					}
				}
			}
		}
		else if (!strcmp(token.string, "both") || !strcmp(token.string, "both_altweap")) {
			qboolean wanted = !strcmp(token.string, altWeapon ? "both_altweap" : "both");

			if (!trap_PC_ReadToken(handle, &token) || strcmp(token.string, "{")) {
				continue;
			}
			if (!wanted) {
				BG_RW_SkipBlock(handle);
			}
			else if (!BG_RW_ParseDefinition(handle, def, ammo)) {
				return qfalse;	// the handle has been freed by the error report
			}
		}
	}

	trap_PC_FreeSource(handle);
	return qtrue;
}

static const char* BG_WeaponFile(int weapon, qboolean* alt) {
	*alt = qfalse;
	switch (weapon) {
	case WP_KNIFE:					return "knife";
	case WP_LUGER:					return "luger";
	case WP_MP40:					return "mp40";
	case WP_GRENADE_LAUNCHER:		return "grenade";
	case WP_PANZERFAUST:			return "panzerfaust";
	case WP_FLAMETHROWER:			return "flamethrower";
	case WP_COLT:					return "colt";
	case WP_THOMPSON:				return "thompson";
	case WP_GRENADE_PINEAPPLE:		return "pineapple";
	case WP_STEN:					return "sten";
	case WP_MEDIC_SYRINGE:			return "syringe";
	case WP_AMMO:					return "ammopack";
	case WP_SILENCER:				return "silenced_luger";
	case WP_DYNAMITE:				return "dynamite";
	case WP_SMOKETRAIL:				return "smoketrail";
	case WP_MEDKIT:					return "medpack";
	case WP_BINOCULARS:				return "binocs";
	case WP_PLIERS:					return "pliers";
	case WP_SMOKE_MARKER:			return "smokemarker";
	case WP_KAR98:					return "kar98";
	case WP_CARBINE:				return "m1_garand";
	case WP_GARAND:					return "m1_garand_s";
	case WP_LANDMINE:				return "landmine";
	case WP_SATCHEL:				return "satchel";
	case WP_SATCHEL_DET:			return "satchel_det";
	case WP_SMOKE_BOMB:				return "smokegrenade";
	case WP_MOBILE_MG42:			return "mg42";
	case WP_K43:					return "k43";
	case WP_FG42:					return "fg42";
	case WP_MORTAR:					return "mortar";
	case WP_AKIMBO_COLT:			return "akimbo_colt";
	case WP_AKIMBO_LUGER:			return "akimbo_luger";
	case WP_GPG40:					return "gpg40";
	case WP_M7:						return "m7";
	case WP_SILENCED_COLT:			return "silenced_colt";
	case WP_GARAND_SCOPE:			*alt = qtrue; return "m1_garand_s";
	case WP_K43_SCOPE:				*alt = qtrue; return "k43";
	case WP_FG42SCOPE:				*alt = qtrue; return "fg42";
	case WP_MORTAR_SET:				return "mortar_set";
	case WP_MEDIC_ADRENALINE:		return "adrenaline";
	case WP_AKIMBO_SILENCEDCOLT:	return "akimbo_silenced_colt";
	case WP_AKIMBO_SILENCEDLUGER:	return "akimbo_silenced_luger";
	case WP_MOBILE_MG42_SET:		*alt = qtrue; return "mg42";
	default:						return NULL;
	}
}

// loads <dir>/<name>.weap into BG_Weapons[weapon]; ammo keys override ammoTableMP
qboolean BG_RegisterWeapon(int weapon, qboolean force) {
	bg_weaponDef_t* def;
	const char* file;
	qboolean alt;
	int handle;

	if (weapon < 0 || weapon >= WP_NUM_WEAPONS) {
		return qfalse;
	}
	def = &BG_Weapons[weapon];
	if (def->registered && !force) {
		return qtrue;
	}
	file = BG_WeaponFile(weapon, &alt);
	if (!file) {
		return qfalse;
	}

	memset(def, 0, sizeof(*def));
	def->registered = qtrue;
	def->weapon = weapon;

	handle = trap_PC_LoadSource(va("%s/%s.weap",
		bg_weaponScriptsDir[0] ? bg_weaponScriptsDir : "weapons", file));
	if (!handle) {
		return qfalse;
	}
	return BG_RegisterWeaponFromWeaponFile(handle, def, &ammoTableMP[weapon], alt);
}
