// g_gametype 6: players vote for the next map during intermission.
// Reconstructed from the N!tmod 2.3.5 binaries.
#include "g_local.h"

#define MV_MAX_MAPS		64
#define MV_MAX_SHOWN	32		// keeps the server commands within their size limit
#define MV_FILE			"mapvoteinfo.cfg"

#define MVF_RANKED		1		// three ranked votes worth 3, 2 and 1
#define MVF_WAIT		2		// intermission waits for enough voters
#define MVF_NOSHUFFLE	8		// keep the file system's order

typedef struct {
	char	name[MAX_QPATH];
	int		votes;
	int		timesPlayed;
	int		lastPlayed;		// maps since last played, -1 = never
	int		totalVotes;
	int		voteEligible;	// times it has been on the ballot
	int		shuffle;
} mapVoteInfo_t;

static mapVoteInfo_t	mv_maps[MV_MAX_MAPS];
static int				mv_sorted[MV_MAX_MAPS];
static int				mv_count;	// maps on the ballot
static int				mv_numMaps;

static int G_MapVoteShown(void) {
	int max = g_maxMapsVotedFor.integer;

	if (max > MV_MAX_SHOWN) {
		max = MV_MAX_SHOWN;
	}
	return mv_count < max ? mv_count : (max > 0 ? max : 0);
}

// ---- history file ----------------------------------------------------------

static void G_mapvoteinfo_read(void) {
	fileHandle_t f;
	char* text, * p, * token;
	mapVoteInfo_t* map = NULL;
	int len, i;

	len = trap_FS_FOpenFile(MV_FILE, &f, FS_READ);
	if (len < 0) {
		G_Printf("mapvoteinfo: no %s yet\n", MV_FILE);
		return;
	}
	text = malloc(len + 1);
	if (!text) {
		trap_FS_FCloseFile(f);
		return;
	}
	trap_FS_Read(text, len, f);
	text[len] = '\0';
	trap_FS_FCloseFile(f);

	p = text;
	while (*(token = COM_Parse(&p))) {
		char key[64], value[MAX_QPATH];

		if (!strcmp(token, "[mapvoteinfo]")) {
			map = NULL;
			continue;
		}
		Q_strncpyz(key, token, sizeof(key));
		token = COM_ParseExt(&p, qfalse);
		if (strcmp(token, "=")) {
			G_Printf("mapvoteinfo: parse error near %s\n", key);
			continue;
		}
		Q_strncpyz(value, COM_ParseExt(&p, qfalse), sizeof(value));

		if (!strcmp(key, "name")) {
			map = NULL;
			for (i = 0; i < mv_numMaps; i++) {
				if (!Q_stricmp(mv_maps[i].name, value)) {
					map = &mv_maps[i];
					break;
				}
			}
		}
		else if (map) {
			if (!strcmp(key, "times_played"))		map->timesPlayed = atoi(value);
			else if (!strcmp(key, "last_played"))	map->lastPlayed = atoi(value);
			else if (!strcmp(key, "total_votes"))	map->totalVotes = atoi(value);
			else if (!strcmp(key, "vote_eligible"))	map->voteEligible = atoi(value);
		}
	}
	free(text);
}

static void G_mapvoteinfo_write(void) {
	fileHandle_t f;
	int i;

	if (trap_FS_FOpenFile(MV_FILE, &f, FS_WRITE) < 0) {
		G_Printf("mapvoteinfo: could not write %s\n", MV_FILE);
		return;
	}
	for (i = 0; i < mv_numMaps; i++) {
		const mapVoteInfo_t* m = &mv_maps[i];
		const char* s = va("[mapvoteinfo]\nname             = %s\ntimes_played     = %d\n"
			"last_played      = %d\ntotal_votes      = %d\nvote_eligible    = %d\n\n",
			m->name, m->timesPlayed, m->lastPlayed, m->totalVotes, m->voteEligible);

		trap_FS_Write(s, strlen(s), f);
	}
	trap_FS_FCloseFile(f);
	G_Printf("mapvoteinfo: wrote %d map vote stats\n", mv_numMaps);
}

// ---- ballot ------------------------------------------------------------------

// maps off the ballot sort last; the rest are shuffled unless flag 8 is set
static int QDECL G_SortMapsByzOrder(const void* a, const void* b) {
	int i = *(const int*)a, j = *(const int*)b;

	if (i == -1 || j == -1) {
		return (i == -1) - (j == -1);
	}
	if (g_mapVoteFlags.integer & MVF_NOSHUFFLE) {
		return i - j;
	}
	return mv_maps[i].shuffle - mv_maps[j].shuffle;
}

// called when intermission starts
void G_MapVoteBegin(void) {
	static char list[8192];
	char* s = list;
	int i, n;

	if (g_gametype.integer != GT_WOLF_MAPVOTE) {
		return;
	}
	for (i = 0; i < level.maxclients; i++) {
		memset(level.clients[i].pers.mapVotes, 0, sizeof(level.clients[i].pers.mapVotes));
	}

	memset(mv_maps, 0, sizeof(mv_maps));
	mv_numMaps = 0;
	n = trap_FS_GetFileList("maps", ".bsp", list, sizeof(list));
	for (i = 0; i < n && mv_numMaps < MV_MAX_MAPS; i++, s += strlen(s) + 1) {
		mapVoteInfo_t* m = &mv_maps[mv_numMaps];
		char* ext;

		Q_strncpyz(m->name, s, sizeof(m->name));
		ext = strstr(m->name, ".bsp");
		if (ext) {
			*ext = '\0';
		}
		// names end up in a console command
		if (!m->name[0] || strpbrk(m->name, "; \"\n")) {
			continue;
		}
		m->lastPlayed = -1;
		m->shuffle = rand();
		mv_numMaps++;
	}
	G_mapvoteinfo_read();

	mv_count = 0;
	for (i = 0; i < MV_MAX_MAPS; i++) {
		mapVoteInfo_t* m = &mv_maps[i];
		qboolean eligible = qtrue;

		mv_sorted[i] = -1;
		if (i >= mv_numMaps) {
			continue;
		}
		if (!Q_stricmp(m->name, level.rawmapname)) {
			m->timesPlayed++;
			m->lastPlayed = 0;
			eligible = qfalse;
		}
		else if (m->lastPlayed != -1 && m->lastPlayed <= g_minMapAge.integer) {
			eligible = qfalse;
		}
		else if (strstr(g_excludedMaps.string, va(":%s:", m->name))) {
			eligible = qfalse;
		}

		if (eligible) {
			mv_sorted[i] = i;
			mv_count++;
		}
		else if (m->lastPlayed != -1) {
			m->lastPlayed++;
		}
	}
	qsort(mv_sorted, MV_MAX_MAPS, sizeof(mv_sorted[0]), G_SortMapsByzOrder);

	for (i = 0; i < G_MapVoteShown(); i++) {
		mv_maps[mv_sorted[i]].voteEligible++;
	}
}

// ---- client commands ---------------------------------------------------------

static qboolean G_MapVoteOpen(gentity_t* ent) {
	int num = ent - g_entities;

	if (g_gametype.integer != GT_WOLF_MAPVOTE) {
		CPx(num, "print \"^3Map voting not enabled!\n\"");
		return qfalse;
	}
	if (g_gamestate.integer != GS_INTERMISSION || !level.intermissiontime) {
		CPx(num, "print \"^3You can only vote during intermission\n\"");
		return qfalse;
	}
	return qtrue;
}

void G_IntermissionMapList(gentity_t* ent) {
	char buf[MAX_STRING_CHARS - 24];
	int i;

	if (!G_MapVoteOpen(ent)) {
		return;
	}
	Com_sprintf(buf, sizeof(buf), "immaplist %d ", g_mapVoteFlags.integer & (MVF_RANKED | 4));
	for (i = 0; i < G_MapVoteShown(); i++) {
		const mapVoteInfo_t* m = &mv_maps[mv_sorted[i]];
		const char* entry = va("%s %d %d %d ", m->name, mv_sorted[i], m->lastPlayed, m->totalVotes);

		if (strlen(buf) + strlen(entry) >= sizeof(buf)) {
			break;
		}
		Q_strcat(buf, sizeof(buf), entry);
	}
	trap_SendServerCommand(ent - g_entities, buf);
}

void G_IntermissionVoteTally(gentity_t* ent) {
	char buf[MAX_STRING_CHARS - 24];
	int i;

	if (!G_MapVoteOpen(ent)) {
		return;
	}
	Q_strncpyz(buf, "imvotetally ", sizeof(buf));
	for (i = 0; i < G_MapVoteShown(); i++) {
		Q_strcat(buf, sizeof(buf), va("%d ", mv_maps[mv_sorted[i]].votes));
	}
	trap_SendServerCommand(ent - g_entities, buf);
}

static void G_MapVoteAdd(int map, int weight) {
	mv_maps[map].votes += weight;
	mv_maps[map].totalVotes += weight;
}

// takes back all of a player's votes (also used on disconnect)
void G_MapVoteRemove(gclient_t* client) {
	int i;

	for (i = 0; i < 3; i++) {
		if (client->pers.mapVotes[i]) {
			// slot i holds a vote of weight i+1, except in single vote mode where it is slot 0
			G_MapVoteAdd(client->pers.mapVotes[i] - 1, -(i + 1));
			client->pers.mapVotes[i] = 0;
		}
	}
}

// "mapvote <map>" or, with ranked voting, "mapvote <weight 1-3> <map>"
void G_IntermissionMapVote(gentity_t* ent) {
	char arg[32];
	qboolean ranked = (g_mapVoteFlags.integer & MVF_RANKED) ? qtrue : qfalse;
	int weight = 1, map, i;
	int* votes;

	if (!G_MapVoteOpen(ent) || trap_Argc() != (ranked ? 3 : 2)) {
		return;
	}
	if (ranked) {
		trap_Argv(1, arg, sizeof(arg));
		weight = atoi(arg);
		if (weight < 1 || weight > 3) {
			return;
		}
	}
	trap_Argv(ranked ? 2 : 1, arg, sizeof(arg));
	map = atoi(arg);

	// only maps that are on the ballot can be voted for
	for (i = 0; i < G_MapVoteShown() && mv_sorted[i] != map; i++) {
	}
	if (!arg[0] || i >= G_MapVoteShown()) {
		return;
	}

	votes = ent->client->pers.mapVotes;
	if (ranked) {
		for (i = 0; i < 3; i++) {
			if (i != weight - 1 && votes[i] == map + 1) {
				CPx(ent - g_entities, "print \"^3Can't vote for the same map twice\n\"");
				return;
			}
		}
	}
	if (votes[weight - 1]) {
		G_MapVoteAdd(votes[weight - 1] - 1, -weight);
	}
	votes[weight - 1] = map + 1;
	G_MapVoteAdd(map, weight);
}

// ---- leaving intermission ----------------------------------------------------

// with flag 2: has a large enough share of the players voted?
qboolean G_MapVoteReady(void) {
	int i, players = 0, voted = 0;

	if (g_gametype.integer != GT_WOLF_MAPVOTE || !(g_mapVoteFlags.integer & MVF_WAIT) || !G_MapVoteShown()) {
		return qtrue;
	}
	for (i = 0; i < level.numConnectedClients; i++) {
		gentity_t* ent = &g_entities[level.sortedClients[i]];
		int* v = ent->client->pers.mapVotes;

		if (ent->client->pers.connected != CON_CONNECTED || (ent->r.svFlags & SVF_BOT) ||
			ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
			continue;
		}
		players++;
		if (v[0] || v[1] || v[2]) {
			voted++;
		}
	}
	return !players || 100.f * voted / players >= g_intermissionReadyPercent.value;
}

// g_resetXPMapCount: wipe everyone's XP every N maps
static void G_MapVoteCountXP(void) {
	char s[16];
	int count;

	if (g_resetXPMapCount.integer <= 0) {
		return;
	}
	trap_Cvar_VariableStringBuffer("g_mapVoteXPCount", s, sizeof(s));
	count = atoi(s) + 1;
	if (count >= g_resetXPMapCount.integer) {
		G_ClearXP();
		count = 0;
	}
	trap_Cvar_Set("g_mapVoteXPCount", va("%i", count));
}

// picks the winner; qfalse means nobody voted and nextmap should run instead
qboolean G_MapVoteExit(void) {
	int i, best = -1;

	if (g_gametype.integer != GT_WOLF_MAPVOTE) {
		return qfalse;
	}
	G_MapVoteCountXP();

	for (i = 0; i < G_MapVoteShown(); i++) {
		mapVoteInfo_t* m = &mv_maps[mv_sorted[i]];
		int age;

		if (m->lastPlayed != -1) {
			m->lastPlayed++;
		}
		age = m->lastPlayed == -1 ? 9999 : m->lastPlayed;

		// most votes wins; a tie goes to the map played longest ago
		if (m->votes > 0 && (best < 0 || m->votes > mv_maps[best].votes ||
			(m->votes == mv_maps[best].votes &&
				age > (mv_maps[best].lastPlayed == -1 ? 9999 : mv_maps[best].lastPlayed)))) {
			best = mv_sorted[i];
		}
	}
	if (mv_numMaps) {
		G_mapvoteinfo_write();
	}
	if (best < 0) {
		return qfalse;
	}
	trap_SendConsoleCommand(EXEC_APPEND, va("map %s;set nextmap %s\n", mv_maps[best].name, g_nextmap.string));
	return qtrue;
}
