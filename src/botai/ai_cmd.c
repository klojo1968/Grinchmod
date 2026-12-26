/*****************************************************************************
 * name:		ai_cmd.c
 *
 * desc:		Wolf bot AI
 *
 *
 *****************************************************************************/

#include "../game/g_local.h"
#include "../game/botlib.h"
#include "../game/be_aas.h"
#include "../game/be_ea.h"
#include "../game/be_ai_char.h"
#include "../game/be_ai_chat.h"
#include "../game/be_ai_gen.h"
#include "../game/be_ai_goal.h"
#include "../game/be_ai_move.h"
#include "../game/be_ai_weap.h"
#include "../botai/botai.h"
 //
#include "ai_main.h"
#include "ai_dmq3.h"
#include "ai_cmd.h"
//
#include "chars.h"				//characteristics
#include "inv.h"				//indexes into the inventory
#include "syn.h"				//synonyms
#include "match.h"				//string matching types and vars

#ifdef DEBUG
#endif //DEBUG

/*
==================
FindClientByName
==================
*/
int FindClientByName(char* name) {
	int i, j;
	char buf[MAX_INFO_STRING];

	for (j = 0; j < level.numConnectedClients; j++) {
		i = level.sortedClients[j];
		ClientName(i, buf, sizeof(buf));
		if (!Q_stricmp(buf, name)) {
			return i;
		}
	}

	for (j = 0; j < level.numConnectedClients; j++) {
		i = level.sortedClients[j];
		ClientName(i, buf, sizeof(buf));
		if (stristr(buf, name)) {
			return i;
		}
	}

	return -1;
}

/*
==================
TeamPlayIsOn
==================
*/

/*
==================
BotMatch_LeaveSubteam
==================
*/

