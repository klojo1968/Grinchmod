// G_ functions reconstructed from the N!tmod 2.3.5 qagame binary
#include <time.h>
#include "g_local.h"

void G_Voice(gentity_t* ent, gentity_t* target, int mode, const char* id, qboolean voiceonly);

// ---- trace and world helpers ----------------------------------------------

void G_TempTraceIgnoreBodies(void) {
	int i;

	for (i = 0; i < BODY_QUEUE_SIZE; i++) {
		if (level.bodyQue[i]) {
			G_TempTraceIgnoreEntity(level.bodyQue[i]);
		}
	}
}

// free entity slots, counting both unused and never-used ones
int G_GentitiesAvailable(void) {
	int count = MAX_GENTITIES - level.num_entities;
	int i;

	for (i = MAX_CLIENTS; i < level.num_entities; i++) {
		if (!g_entities[i].inuse) {
			count++;
		}
	}
	return count;
}

// next missile of the given weapon after 'from' (NULL starts at the beginning)
gentity_t* G_FindMissileBis(gentity_t* from, int weapon) {
	int i = from ? (from - g_entities) + 1 : 0;

	for (; i < level.num_entities; i++) {
		gentity_t* ent = &g_entities[i];

		if (ent->inuse && ent->s.eType == ET_MISSILE && ent->s.weapon == weapon) {
			return ent;
		}
	}
	return NULL;
}

static void G_TestEntityMove(gentity_t* ent, const vec3_t start, const vec3_t end) {
	trace_t tr;
	int mask = ent->clipmask ? ent->clipmask : CONTENTS_SOLID;

	if (ent->client) {
		trap_TraceCapsule(&tr, start, ent->r.mins, ent->r.maxs, end, ent->s.number, mask);
		VectorCopy(tr.endpos, ent->client->ps.origin);
	}
	else {
		trap_Trace(&tr, start, ent->r.mins, ent->r.maxs, end, ent->s.number, mask);
	}
	VectorCopy(tr.endpos, ent->s.pos.trBase);
}

void G_TestEntityDropToFloor(gentity_t* ent, float maxDrop) {
	vec3_t start, end;

	VectorCopy(ent->client ? ent->client->ps.origin : ent->s.pos.trBase, start);
	VectorCopy(start, end);
	end[2] -= maxDrop;
	G_TestEntityMove(ent, start, end);
}

void G_TestEntityMoveTowardsPos(gentity_t* ent, const vec3_t pos) {
	vec3_t start;

	VectorCopy(ent->client ? ent->client->ps.origin : ent->s.pos.trBase, start);
	G_TestEntityMove(ent, start, pos);
}

// debug box drawn by the client's rail trail code (type 1)
void G_RailBox(const vec3_t origin, const vec3_t mins, const vec3_t maxs, const vec3_t color, int index) {
	vec3_t b1, b2;
	gentity_t* te;
	int i;

	VectorAdd(origin, mins, b1);
	VectorAdd(origin, maxs, b2);

	te = G_TempEntity(b1, EV_RAILTRAIL);
	VectorCopy(b2, te->s.origin2);
	for (i = 0; i < 3; i++) {
		te->s.angles[i] = (int)(color[i] * 255);
	}
	te->s.dmgFlags = 1;
	te->s.effect1Time = index + 1;
}

// removes 'value' from the configstrings start+1 .. start+max-1 and closes the gap
void G_RemoveConfigstringIndex(const char* value, int start, int max) {
	char s[MAX_STRING_CHARS];
	int i;

	if (!value || !value[0]) {
		return;
	}
	for (i = 1; i < max; i++) {
		trap_GetConfigstring(start + i, s, sizeof(s));
		if (!s[0]) {
			return;
		}
		if (!strcmp(s, value)) {
			break;
		}
	}
	if (i >= max) {
		return;
	}
	trap_SetConfigstring(start + i, "");
	for (; i < max - 1; i++) {
		trap_GetConfigstring(start + i + 1, s, sizeof(s));
		trap_SetConfigstring(start + i, s);
		trap_SetConfigstring(start + i + 1, "");
	}
}

// ---- players and teams ----------------------------------------------------

void G_TeamCountPlayers(void) {
	int axis = 0, allies = 0, i;

	for (i = 0; i < level.numConnectedClients; i++) {
		team_t team = level.clients[level.sortedClients[i]].sess.sessionTeam;

		if (team == TEAM_AXIS) {
			axis++;
		}
		else if (team == TEAM_ALLIES) {
			allies++;
		}
	}
	level.numTeamClients[0] = axis;
	level.numTeamClients[1] = allies;
}

// teammates of ent playing or about to play playerClass; -1 counts the whole team including ent
int G_ClassCount(gentity_t* ent, int playerClass) {
	int count = (playerClass == -1);
	int i;

	for (i = 0; i < level.numConnectedClients; i++) {
		int num = level.sortedClients[i];
		clientSession_t* sess = &level.clients[num].sess;

		if (num == ent - g_entities || sess->sessionTeam != ent->client->sess.sessionTeam) {
			continue;
		}
		if (playerClass == -1 || sess->playerType == playerClass || sess->latchPlayerType == playerClass) {
			count++;
		}
	}
	return count;
}

// 1 = both facing the same way, 2 = facing each other, 0 = neither
int G_GetEnemyPosition(gentity_t* ent, gentity_t* other) {
	vec3_t a, b;
	float dot;

	AngleVectors(ent->client->ps.viewangles, a, NULL, NULL);
	AngleVectors(other->client->ps.viewangles, b, NULL, NULL);
	dot = DotProduct(a, b);

	if (dot > 0.6f) {
		return 1;
	}
	return dot < -0.6f ? 2 : 0;
}

void G_UpdateKillingSpreeForMapEnd(gentity_t* ent) {
	playerState_t* ps = &ent->client->ps;

	if (BG_GetKillSpree(ps) > BG_GetStatBestSpree(ps)) {
		BG_SetStatBestSpree(ps, BG_GetKillSpree(ps));
	}
	BG_SetKillSpree(ps, 0);
}

void G_removeSpecInvite(int team) {
	int i;

	for (i = 0; i < level.numConnectedClients; i++) {
		gentity_t* ent = &g_entities[level.sortedClients[i]];

		if (ent->inuse && !ent->client->sess.referee) {
			ent->client->sess.spec_invite &= ~team;
		}
	}
}

// the .weap GibbingWeapon key wins; without it, explosives gib
qboolean G_WeaponCanGib(int mod) {
	int setting = BG_Weapons[BG_WeaponForMOD(mod)].gibbingWeapon;

	if (setting) {
		return setting == 1;
	}
	return G_WeaponIsExplosive(mod) ? qtrue : qfalse;
}

// ---- messages and sounds --------------------------------------------------

void G_HQSay(gentity_t* other, int color, const char* name, const char* message) {
	if (!other || !other->inuse || !other->client) {
		return;
	}
	trap_SendServerCommand(other - g_entities,
		va("gamechat \"%s%c%c%s\" 1", name, Q_COLOR_ESCAPE, color, message));
}

void G_SendVoiceChat(int clientNum, const char* id) {
	G_Voice(&g_entities[clientNum], NULL, SAY_TEAM, id, qfalse);
}

// plays a sound that only ent's client hears
void G_ClientSound(gentity_t* ent, int soundIndex) {
	gentity_t* te;

	if (!ent || !ent->client) {
		return;
	}
	te = G_TempEntity(vec3_origin, EV_GLOBAL_CLIENT_SOUND);
	te->s.eventParm = soundIndex;
	te->s.teamNum = ent->client - level.clients;
	te->r.svFlags = SVF_SINGLECLIENT;
	te->r.singleClient = ent - g_entities;
}

static void G_SendEntitySound(gentity_t* ent, const char* sound, int volume, const char* mode) {
	trap_SendServerCommand(-1, va("entitySound %d %s %d %i %i %i %s", ent->s.number, sound, volume,
		(int)ent->s.pos.trBase[0], (int)ent->s.pos.trBase[1], (int)ent->s.pos.trBase[2], mode));
}

void G_EntitySound(gentity_t* ent, const char* sound, int volume) {
	G_SendEntitySound(ent, sound, volume, "normal");
}

void G_EntitySoundNoCut(gentity_t* ent, const char* sound, int volume) {
	G_SendEntitySound(ent, sound, volume, "noCut");
}

// ---- time and hashing -----------------------------------------------------

int G_ConvertQtime(const qtime_t* qt) {
	struct tm t;

	memset(&t, 0, sizeof(t));
	t.tm_sec = qt->tm_sec;
	t.tm_min = qt->tm_min;
	t.tm_hour = qt->tm_hour;
	t.tm_mday = qt->tm_mday;
	t.tm_mon = qt->tm_mon;
	t.tm_year = qt->tm_year;
	t.tm_wday = qt->tm_wday;
	t.tm_yday = qt->tm_yday;
	t.tm_isdst = qt->tm_isdst;
	return (int)mktime(&t);
}

int G_GetCurrentTime(void) {
	qtime_t qt;

	trap_RealTime(&qt);
	return G_ConvertQtime(&qt);
}

static const char* G_FormatNow(char* out, size_t size, const char* format) {
	time_t now;

	if (time(&now) == (time_t)-1) {
		return "";
	}
	strftime(out, size, format, localtime(&now));
	return out;
}

const char* G_GetDateAndTime(void) {
	static char out[50];
	return G_FormatNow(out, sizeof(out), "%m-%d-%y %H:%M:%S");
}

const char* G_GetDateAndTimeFileName(void) {
	static char out[50];
	return G_FormatNow(out, sizeof(out), "%m-%d-%y_%H-%M-%S");
}

const char* G_GetRealTime(void) {
	qtime_t qt;

	trap_RealTime(&qt);
	return va("%2i:%s%i:%s%i", qt.tm_hour, qt.tm_min > 9 ? "" : "0", qt.tm_min,
		qt.tm_sec > 9 ? "" : "0", qt.tm_sec);
}

#define ROL(v, n) (((v) << (n)) | ((v) >> (32 - (n))))

// SHA-1 of a string as 40 upper case hex digits
const char* G_SHA1(const char* string) {
	unsigned int h[5] = { 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0 };
	unsigned int len = strlen(string);
	unsigned int blocks = (len + 8) / 64 + 1;
	unsigned int b, i;

	for (b = 0; b < blocks; b++) {
		unsigned int w[80], a, x, c, d, e;
		unsigned char chunk[64];

		for (i = 0; i < 64; i++) {
			unsigned int pos = b * 64 + i;
			chunk[i] = pos < len ? (unsigned char)string[pos] : pos == len ? 0x80 : 0;
		}
		for (i = 0; i < 16; i++) {
			w[i] = ((unsigned int)chunk[i * 4] << 24) | (chunk[i * 4 + 1] << 16) |
				(chunk[i * 4 + 2] << 8) | chunk[i * 4 + 3];
		}
		if (b == blocks - 1) {
			w[14] = len >> 29;
			w[15] = len << 3;
		}
		for (i = 16; i < 80; i++) {
			w[i] = ROL(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
		}

		a = h[0]; x = h[1]; c = h[2]; d = h[3]; e = h[4];
		for (i = 0; i < 80; i++) {
			unsigned int f, k, t;

			if (i < 20)			{ f = (x & c) | (~x & d);			k = 0x5A827999; }
			else if (i < 40)	{ f = x ^ c ^ d;					k = 0x6ED9EBA1; }
			else if (i < 60)	{ f = (x & c) | (x & d) | (c & d);	k = 0x8F1BBCDC; }
			else				{ f = x ^ c ^ d;					k = 0xCA62C1D6; }

			t = ROL(a, 5) + f + e + k + w[i];
			e = d; d = c; c = ROL(x, 30); x = a; a = t;
		}
		h[0] += a; h[1] += x; h[2] += c; h[3] += d; h[4] += e;
	}
	return va("%08X%08X%08X%08X%08X", h[0], h[1], h[2], h[3], h[4]);
}

// ---- gameplay ----------------------------------------------------------------

// forgets which entities were skipped, without relinking them
void G_InitTempTraceIgnoreEnts(void) {
	memset(level.tempTraceIgnoreEnts, 0, sizeof(level.tempTraceIgnoreEnts));
}

// keeps ps.identifyClientHealth current, dropping the target if ent may no longer see it
void G_SetIdentifyClient(gentity_t* ent) {
	playerState_t* ps = &ent->client->ps;
	gentity_t* target;

	if (ps->identifyClient < 0 || ps->identifyClient >= MAX_CLIENTS) {
		return;
	}
	target = &g_entities[ps->identifyClient];
	if (!target->inuse || !target->client) {
		return;
	}
	if (ent->client->sess.sessionTeam == target->client->sess.sessionTeam ||
		target->client->ps.powerups[PW_OPS_DISGUISED] || (ps->pm_flags & PMF_FOLLOW)) {
		ps->identifyClientHealth = target->health;
	}
	else {
		ps->identifyClient = -1;
		ps->identifyClientHealth = 0;
	}
}

// g_dragCorpse: pull a body along when the dragger is 40 to 85 units away
qboolean G_DragCorpse(gentity_t* dragger, gentity_t* body) {
	vec3_t dir, push;

	if (!g_dragCorpse.integer) {
		return qfalse;
	}
	VectorSubtract(dragger->r.currentOrigin, body->r.currentOrigin, dir);
	dir[2] = 0;
	{
		float dist = VectorNormalize(dir);

		if (dist > 85 || dist < 40) {
			return qfalse;
		}
	}
	push[0] = dir[0] * 110 - body->client->ps.velocity[0];
	push[1] = dir[1] * 110 - body->client->ps.velocity[1];
	push[2] = 0;

	VectorAdd(body->s.pos.trDelta, push, body->s.pos.trDelta);
	VectorAdd(body->client->ps.velocity, push, body->client->ps.velocity);
	return qtrue;
}

// shows g_msg1, g_msg2, ... in turn, one per call; an empty cvar ends the list
void G_PrintBanners(void) {
	static int next = 1;
	char msg[256];

	trap_Cvar_VariableStringBuffer(va("g_msg%d", next), msg, sizeof(msg));
	if (!msg[0]) {
		next = 1;
		trap_Cvar_VariableStringBuffer("g_msg1", msg, sizeof(msg));
		if (!msg[0]) {
			return;
		}
	}
	next++;
	trap_SendServerCommand(-1, va("cp \"%s\"", msg));
}

// kill spree counter: positive = kills in a row, negative = deaths in a row
void G_UpdateKillingSpree(gentity_t* ent, gentity_t* attacker, qboolean died) {
	playerState_t* ps = &ent->client->ps;
	int spree = BG_GetKillSpree(ps);
	int next;

	if (!died) {
		next = spree < 0 ? 1 : spree + 1;
		if (spree < -9) {
			trap_SendServerCommand(-1, va("chat \"%s^g's death spree ended after ^1%d ^gdeaths!\" -2",
				ent->client->pers.netname, -spree));
		}
		BG_SetKillSpree(ps, next);
		return;
	}

	next = spree > 0 ? 0 : spree - 1;
	if (spree > 4) {
		if (attacker && attacker != ent && attacker->client) {
			trap_SendServerCommand(-1, va("chat \"%s^g's killing spree ended by %s%s ^gafter ^2%d ^gkills!\" -2",
				ent->client->pers.netname, OnSameTeam(ent, attacker) ? "^1TEAMMATE ^7" : "^7",
				attacker->client->pers.netname, spree));
		}
		else {
			trap_SendServerCommand(-1, va("chat \"%s ^gended his own killing spree after ^2%d ^gkills!\" -2",
				ent->client->pers.netname, spree));
		}
	}
	if (spree > BG_GetStatBestSpree(ps)) {
		BG_SetStatBestSpree(ps, spree);
	}
	BG_SetKillSpree(ps, next);
}
