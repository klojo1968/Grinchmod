// map vote view of the debriefing screen (g_gametype 6)
#include "cg_local.h"

#define MV_MAX		32
#define MV_TOP		56
#define MV_ROW		17
#define MV_PER_COL	16

typedef struct {
	char	name[MAX_QPATH];
	int		id;
	int		lastPlayed;
	int		totalVotes;
	int		votes;
} cgMapVote_t;

static cgMapVote_t	mv[MV_MAX];
static int			mvCount;
static int			mvFlags;
static int			mvMine[3];		// map id + 1 per vote slot, slot i is worth i + 1
static qboolean		mvReceived;

void CG_MapVote_Reset(void) {
	mvCount = mvFlags = 0;
	mvReceived = qfalse;
	memset(mvMine, 0, sizeof(mvMine));
}

// called about once a second while the debriefing is up
void CG_MapVote_Request(void) {
	if (cgs.gametype != GT_WOLF_MAPVOTE) {
		return;
	}
	if (!mvReceived) {
		trap_SendClientCommand("immaplist");
	}
	else if (cgs.dbMode == 3) {
		trap_SendClientCommand("imvotetally");
	}
}

qboolean CG_MapVote_ServerCommand(const char* cmd) {
	int i;

	if (!Q_stricmp(cmd, "immaplist")) {
		mvFlags = atoi(CG_Argv(1));
		mvCount = 0;
		for (i = 2; i + 3 < trap_Argc() && mvCount < MV_MAX; i += 4) {
			cgMapVote_t* m = &mv[mvCount++];

			Q_strncpyz(m->name, CG_Argv(i), sizeof(m->name));
			m->id = atoi(CG_Argv(i + 1));
			m->lastPlayed = atoi(CG_Argv(i + 2));
			m->totalVotes = atoi(CG_Argv(i + 3));
			m->votes = 0;
		}
		mvReceived = qtrue;
		return qtrue;
	}

	if (!Q_stricmp(cmd, "imvotetally")) {
		for (i = 0; i < mvCount && i + 1 < trap_Argc(); i++) {
			mv[i].votes = atoi(CG_Argv(i + 1));
		}
		return qtrue;
	}

	return qfalse;
}

static void CG_MapVote_RowRect(int i, float* x, float* y, float* w) {
	qboolean two = mvCount > MV_PER_COL;

	*w = two ? 308 : 500;
	*x = two ? (i < MV_PER_COL ? 10 : 322) : 70;
	*y = MV_TOP + (i % MV_PER_COL) * MV_ROW;
}

static void CG_MapVote_Text(float x, float y, vec4_t color, const char* s) {
	CG_Text_Paint_Ext(x, y, 0.17f, 0.19f, color, s, 0, 0, 0, &cgs.media.limboFont2);
}

void CG_MapVote_Draw(void) {
	vec4_t	back = { 0.f, 0.f, 0.f, 0.75f };
	vec4_t	border = { 0.5f, 0.5f, 0.5f, 0.5f };
	vec4_t	hover = { 0.3f, 0.35f, 0.3f, 0.8f };
	vec4_t	chosen = { 0.2f, 0.45f, 0.2f, 0.9f };
	qboolean ranked = (mvFlags & 1) ? qtrue : qfalse;
	int		i, slot;

	CG_FillRect(6, 24, 628, 326, back);
	CG_DrawRect_FixedBorder(6, 24, 628, 326, 1, border);
	CG_MapVote_Text(14, 38, colorWhite, ranked ?
		"VOTE FOR THE NEXT MAP - click 1, 2 or 3 to rank your choices" :
		"VOTE FOR THE NEXT MAP - click a map");

	if (!mvCount) {
		CG_MapVote_Text(14, 70, colorWhite, mvReceived ? "No maps to vote for" : "Waiting for map list...");
		return;
	}

	for (i = 0; i < mvCount; i++) {
		float x, y, w;
		qboolean mine = !ranked && mvMine[0] == mv[i].id + 1;

		CG_MapVote_RowRect(i, &x, &y, &w);
		if (mine) {
			CG_FillRect(x, y, w, MV_ROW - 1, chosen);
		}
		else if (BG_CursorInRect(&(rectDef_t){ x, y, w, MV_ROW - 1 })) {
			CG_FillRect(x, y, w, MV_ROW - 1, hover);
		}
		CG_MapVote_Text(x + 4, y + 12, colorWhite, mv[i].name);
		CG_MapVote_Text(x + w - (ranked ? 112 : 50), y + 12, colorYellow, va("%i", mv[i].votes));

		for (slot = 0; ranked && slot < 3; slot++) {
			// first choice is worth 3 votes
			float bx = x + w - 60 + slot * 20;

			if (mvMine[2 - slot] == mv[i].id + 1) {
				CG_FillRect(bx, y + 1, 18, MV_ROW - 3, chosen);
			}
			CG_DrawRect_FixedBorder(bx, y + 1, 18, MV_ROW - 3, 1, border);
			CG_MapVote_Text(bx + 6, y + 12, colorWhite, va("%i", slot + 1));
		}
	}
}

qboolean CG_MapVote_Click(void) {
	int i, slot;

	for (i = 0; i < mvCount; i++) {
		float x, y, w;
		rectDef_t r;

		CG_MapVote_RowRect(i, &x, &y, &w);

		if (!(mvFlags & 1)) {
			r.x = x; r.y = y; r.w = w; r.h = MV_ROW - 1;
			if (BG_CursorInRect(&r)) {
				mvMine[0] = mv[i].id + 1;
				trap_SendClientCommand(va("mapvote %i", mv[i].id));
				return qtrue;
			}
			continue;
		}

		for (slot = 0; slot < 3; slot++) {
			int weight = 3 - slot;
			int other;

			r.x = x + w - 60 + slot * 20; r.y = y + 1; r.w = 18; r.h = MV_ROW - 3;
			if (!BG_CursorInRect(&r)) {
				continue;
			}
			// the server refuses the same map in two slots
			for (other = 0; other < 3; other++) {
				if (other != weight - 1 && mvMine[other] == mv[i].id + 1) {
					return qtrue;
				}
			}
			mvMine[weight - 1] = mv[i].id + 1;
			trap_SendClientCommand(va("mapvote %i %i", weight, mv[i].id));
			return qtrue;
		}
	}
	return qfalse;
}
