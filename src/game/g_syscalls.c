// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "g_local.h"

// this file is only included when building a dll
// g_syscalls.asm is included instead when building a qvm

static intptr_t(QDECL* syscall)(intptr_t arg, ...) = (intptr_t(QDECL*)(intptr_t, ...)) - 1;

#if defined(__MACOS__)
#ifndef __GNUC__
#pragma export on
#endif
#endif
void dllEntry(intptr_t(QDECL* syscallptr)(intptr_t arg, ...)) {
	syscall = syscallptr;
}
#if defined(__MACOS__)
#ifndef __GNUC__
#pragma export off
#endif
#endif

int PASSFLOAT(float x) {
	float	floatTemp;
	floatTemp = x;
	return *(int*)&floatTemp;
}

void	trap_Printf(const char* fmt) {
	syscall(G_PRINT, fmt);
}

void	trap_Error(const char* fmt) {
	syscall(G_ERROR, fmt);
}

int		trap_Milliseconds(void) {
	return syscall(G_MILLISECONDS);
}
int		trap_Argc(void) {
	return syscall(G_ARGC);
}

void	trap_Argv(int n, char* buffer, int bufferLength) {
	syscall(G_ARGV, n, buffer, bufferLength);
}

int		trap_FS_FOpenFile(const char* qpath, fileHandle_t* f, fsMode_t mode) {
	return syscall(G_FS_FOPEN_FILE, qpath, f, mode);
}

void	trap_FS_Read(void* buffer, int len, fileHandle_t f) {
	syscall(G_FS_READ, buffer, len, f);
}

int		trap_FS_Write(const void* buffer, int len, fileHandle_t f) {
	return syscall(G_FS_WRITE, buffer, len, f);
}

int		trap_FS_Rename(const char* from, const char* to) {
	return syscall(G_FS_RENAME, from, to);
}

void	trap_FS_FCloseFile(fileHandle_t f) {
	syscall(G_FS_FCLOSE_FILE, f);
}

int trap_FS_GetFileList(const char* path, const char* extension, char* listbuf, int bufsize) {
	return syscall(G_FS_GETFILELIST, path, extension, listbuf, bufsize);
}

void	trap_SendConsoleCommand(int exec_when, const char* text) {
	syscall(G_SEND_CONSOLE_COMMAND, exec_when, text);
}

void	trap_Cvar_Register(vmCvar_t* cvar, const char* var_name, const char* value, int flags) {
	syscall(G_CVAR_REGISTER, cvar, var_name, value, flags);
}

void	trap_Cvar_Update(vmCvar_t* cvar) {
	syscall(G_CVAR_UPDATE, cvar);
}

void trap_Cvar_Set(const char* var_name, const char* value) {
	syscall(G_CVAR_SET, var_name, value);
}

int trap_Cvar_VariableIntegerValue(const char* var_name) {
	return syscall(G_CVAR_VARIABLE_INTEGER_VALUE, var_name);
}

void trap_Cvar_VariableStringBuffer(const char* var_name, char* buffer, int bufsize) {
	syscall(G_CVAR_VARIABLE_STRING_BUFFER, var_name, buffer, bufsize);
}

void trap_Cvar_LatchedVariableStringBuffer(const char* var_name, char* buffer, int bufsize) {
	syscall(G_CVAR_LATCHEDVARIABLESTRINGBUFFER, var_name, buffer, bufsize);
}

void trap_LocateGameData(gentity_t* gEnts, int numGEntities, int sizeofGEntity_t,
	playerState_t* clients, int sizeofGClient) {
	syscall(G_LOCATE_GAME_DATA, gEnts, numGEntities, sizeofGEntity_t, clients, sizeofGClient);
}

void trap_DropClient(int clientNum, const char* reason, int length) {
	syscall(G_DROP_CLIENT, clientNum, reason, length);
}

void trap_SendServerCommand(int clientNum, const char* text) {
	// rain - #433 - commands over 1022 chars will crash the
	// client engine upon receipt, so ignore them
	if (strlen(text) > 1022) {
		G_LogPrintf("%s: trap_SendServerCommand( %d, ... ) length exceeds 1022.\n", GAMEVERSION, clientNum);
		G_LogPrintf("%s: text [%s]\n", GAMEVERSION, text);
		return;
	}
	syscall(G_SEND_SERVER_COMMAND, clientNum, text);
}

void trap_SetConfigstring(int num, const char* string) {
	syscall(G_SET_CONFIGSTRING, num, string);
}

void trap_GetConfigstring(int num, char* buffer, int bufferSize) {
	syscall(G_GET_CONFIGSTRING, num, buffer, bufferSize);
}

void trap_GetUserinfo(int num, char* buffer, int bufferSize) {
	syscall(G_GET_USERINFO, num, buffer, bufferSize);
}

void trap_SetUserinfo(int num, const char* buffer) {
	syscall(G_SET_USERINFO, num, buffer);
}

void trap_GetServerinfo(char* buffer, int bufferSize) {
	syscall(G_GET_SERVERINFO, buffer, bufferSize);
}

void trap_SetBrushModel(gentity_t* ent, const char* name) {
	syscall(G_SET_BRUSH_MODEL, ent, name);
}

void trap_Trace(trace_t* results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask) {
	syscall(G_TRACE, results, start, mins, maxs, end, passEntityNum, contentmask);
}

void trap_TraceNoEnts(trace_t* results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask) {
	syscall(G_TRACE, results, start, mins, maxs, end, -2, contentmask);
}

void trap_TraceCapsule(trace_t* results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask) {
	syscall(G_TRACECAPSULE, results, start, mins, maxs, end, passEntityNum, contentmask);
}

void trap_TraceCapsuleNoEnts(trace_t* results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask) {
	syscall(G_TRACECAPSULE, results, start, mins, maxs, end, -2, contentmask);
}

int trap_PointContents(const vec3_t point, int passEntityNum) {
	return syscall(G_POINT_CONTENTS, point, passEntityNum);
}

qboolean trap_InPVS(const vec3_t p1, const vec3_t p2) {
	return syscall(G_IN_PVS, p1, p2);
}

void trap_AdjustAreaPortalState(gentity_t* ent, qboolean open) {
	syscall(G_ADJUST_AREA_PORTAL_STATE, ent, open);
}

void trap_LinkEntity(gentity_t* ent) {
	syscall(G_LINKENTITY, ent);
}

void trap_UnlinkEntity(gentity_t* ent) {
	syscall(G_UNLINKENTITY, ent);
}

int trap_EntitiesInBox(const vec3_t mins, const vec3_t maxs, int* list, int maxcount) {
	return syscall(G_ENTITIES_IN_BOX, mins, maxs, list, maxcount);
}

qboolean trap_EntityContactCapsule(const vec3_t mins, const vec3_t maxs, const gentity_t* ent) {
	return syscall(G_ENTITY_CONTACTCAPSULE, mins, maxs, ent);
}

int trap_BotAllocateClient(int clientNum) {
	return syscall(G_BOT_ALLOCATE_CLIENT, clientNum);
}

#ifdef DEBUG
//#define FAKELAG
#ifdef FAKELAG
#define	MAX_USERCMD_BACKUP	256
#define	MAX_USERCMD_MASK	(MAX_USERCMD_BACKUP - 1)

static usercmd_t cmds[MAX_CLIENTS][MAX_USERCMD_BACKUP];
static int cmdNumber[MAX_CLIENTS];
#endif // FAKELAG
#endif // DEBUG

void trap_GetUsercmd(int clientNum, usercmd_t* cmd) {
	syscall(G_GET_USERCMD, clientNum, cmd);

#ifdef FAKELAG
	{
		char s[MAX_STRING_CHARS];
		int fakeLag;

		trap_Cvar_VariableStringBuffer("g_fakelag", s, sizeof(s));
		fakeLag = atoi(s);
		if (fakeLag < 0)
			fakeLag = 0;

		if (fakeLag) {
			int i;
			int realcmdtime, thiscmdtime;

			// store our newest usercmd
			cmdNumber[clientNum]++;
			memcpy(&cmds[clientNum][cmdNumber[clientNum] & MAX_USERCMD_MASK], cmd, sizeof(usercmd_t));

			// find a usercmd that is fakeLag msec behind
			i = cmdNumber[clientNum] & MAX_USERCMD_MASK;
			realcmdtime = cmds[clientNum][i].serverTime;
			i--;
			do {
				thiscmdtime = cmds[clientNum][i & MAX_USERCMD_MASK].serverTime;

				if (realcmdtime - thiscmdtime > fakeLag) {
					// found the right one
					cmd = &cmds[clientNum][i & MAX_USERCMD_MASK];
					return;
				}

				i--;
			} while ((i & MAX_USERCMD_MASK) != (cmdNumber[clientNum] & MAX_USERCMD_MASK));

			// didn't find a proper one, just use the oldest one we have
			cmd = &cmds[clientNum][(cmdNumber[clientNum] - 1) & MAX_USERCMD_MASK];
			return;
		}
	}
#endif // FAKELAG
}

qboolean trap_GetEntityToken(char* buffer, int bufferSize) {
	return syscall(G_GET_ENTITY_TOKEN, buffer, bufferSize);
}

int trap_DebugPolygonCreate(int color, int numPoints, vec3_t* points) {
	return syscall(G_DEBUG_POLYGON_CREATE, color, numPoints, points);
}

int trap_RealTime(qtime_t* qtime) {
	return syscall(G_REAL_TIME, qtime);
}

void trap_SnapVector(float* v) {
	syscall(G_SNAPVECTOR, v);
	return;
}

qboolean trap_GetTag(int clientNum, int tagFileNumber, char* tagName, orientation_t* or ) {
	return syscall(G_GETTAG, clientNum, tagFileNumber, tagName, or );
}

qboolean trap_LoadTag(const char* filename) {
	return syscall(G_REGISTERTAG, filename);
}

// BotLib traps start here
int trap_BotLibSetup(void) {
	return syscall(BOTLIB_SETUP);
}

int trap_BotLibShutdown(void) {
	return syscall(BOTLIB_SHUTDOWN);
}

int trap_BotLibVarSet(char* var_name, char* value) {
	return syscall(BOTLIB_LIBVAR_SET, var_name, value);
}

int trap_PC_AddGlobalDefine(char* define) {
	return syscall(BOTLIB_PC_ADD_GLOBAL_DEFINE, define);
}

int trap_PC_LoadSource(const char* filename) {
	return syscall(BOTLIB_PC_LOAD_SOURCE, filename);
}

int trap_PC_FreeSource(int handle) {
	return syscall(BOTLIB_PC_FREE_SOURCE, handle);
}

int trap_PC_ReadToken(int handle, pc_token_t* pc_token) {
	return syscall(BOTLIB_PC_READ_TOKEN, handle, pc_token);
}

int trap_PC_SourceFileAndLine(int handle, char* filename, int* line) {
	return syscall(BOTLIB_PC_SOURCE_FILE_AND_LINE, handle, filename, line);
}

int trap_BotLibStartFrame(float time) {
	return syscall(BOTLIB_START_FRAME, PASSFLOAT(time));
}

int trap_BotLibUpdateEntity(int ent, void /* struct bot_updateentity_s */* bue) {
	return syscall(BOTLIB_UPDATENTITY, ent, bue);
}

int trap_BotGetSnapshotEntity(int clientNum, int sequence) {
	return syscall(BOTLIB_GET_SNAPSHOT_ENTITY, clientNum, sequence);
}

int trap_BotGetServerCommand(int clientNum, char* message, int size) {
	return syscall(BOTLIB_GET_CONSOLE_MESSAGE, clientNum, message, size);
}

void trap_BotUserCommand(int clientNum, usercmd_t* ucmd) {
	syscall(BOTLIB_USER_COMMAND, clientNum, ucmd);
}

void trap_AAS_EntityInfo(int entnum, void /* struct aas_entityinfo_s */* info) {
	syscall(BOTLIB_AAS_ENTITY_INFO, entnum, info);
}

int trap_AAS_Initialized(void) {
	return syscall(BOTLIB_AAS_INITIALIZED);
}

float trap_AAS_Time(void) {
	int temp;
	temp = syscall(BOTLIB_AAS_TIME);
	return (*(float*)&temp);
}

// Ridah, multiple AAS files
void trap_AAS_SetCurrentWorld(int index) {
	// Gordon: stubbed out: we only use one aas
//	syscall( BOTLIB_AAS_SETCURRENTWORLD, index );
}
// done.

int trap_AAS_PointAreaNum(vec3_t point) {
	return syscall(BOTLIB_AAS_POINT_AREA_NUM, point);
}

int trap_AAS_TraceAreas(vec3_t start, vec3_t end, int* areas, vec3_t* points, int maxareas) {
	return syscall(BOTLIB_AAS_TRACE_AREAS, start, end, areas, points, maxareas);
}

int trap_AAS_BBoxAreas(vec3_t absmins, vec3_t absmaxs, int* areas, int maxareas) {
	return syscall(BOTLIB_AAS_BBOX_AREAS, absmins, absmaxs, areas, maxareas);
}

void trap_AAS_AreaCenter(int areanum, vec3_t center) {
	syscall(BOTLIB_AAS_AREA_CENTER, areanum, center);
}

qboolean trap_AAS_AreaWaypoint(int areanum, vec3_t center) {
	return syscall(BOTLIB_AAS_AREA_WAYPOINT, areanum, center);
}

int trap_AAS_PointContents(vec3_t point) {
	return syscall(BOTLIB_AAS_POINT_CONTENTS, point);
}

int trap_AAS_ValueForBSPEpairKey(int ent, char* key, char* value, int size) {
	return syscall(BOTLIB_AAS_VALUE_FOR_BSP_EPAIR_KEY, ent, key, value, size);
}

int trap_AAS_AreaReachability(int areanum) {
	return syscall(BOTLIB_AAS_AREA_REACHABILITY, areanum);
}

int trap_AAS_AreaLadder(int areanum) {
	return syscall(BOTLIB_AAS_AREA_LADDER, areanum);
}

int trap_AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags) {
	return syscall(BOTLIB_AAS_AREA_TRAVEL_TIME_TO_GOAL_AREA, areanum, origin, goalareanum, travelflags);
}

int trap_AAS_PredictClientMovement(void /* struct aas_clientmove_s */* move, int entnum, vec3_t origin, int presencetype, int onground, vec3_t velocity, vec3_t cmdmove, int cmdframes, int maxframes, float frametime, int stopevent, int stopareanum, int visualize) {
	return syscall(BOTLIB_AAS_PREDICT_CLIENT_MOVEMENT, move, entnum, origin, presencetype, onground, velocity, cmdmove, cmdframes, maxframes, PASSFLOAT(frametime), stopevent, stopareanum, visualize);
}

// Ridah, route-tables

//qboolean trap_AAS_RT_GetHidePos( vec3_t srcpos, int srcnum, int srcarea, vec3_t destpos, int destnum, int destarea, vec3_t returnPos ) {
//	return syscall( BOTLIB_AAS_RT_GETHIDEPOS, srcpos, srcnum, srcarea, destpos, destnum, destarea, returnPos );
//}

//int trap_AAS_FindAttackSpotWithinRange(int srcnum, int rangenum, int enemynum, float rangedist, int travelflags, float *outpos) {
//	return syscall( BOTLIB_AAS_FINDATTACKSPOTWITHINRANGE, srcnum, rangenum, enemynum, PASSFLOAT(rangedist), travelflags, outpos );
//}

int trap_AAS_ListAreasInRange(vec3_t srcpos, int srcarea, float range, int travelflags, float** outareas, int maxareas) {
	return syscall(BOTLIB_AAS_LISTAREASINRANGE, srcpos, srcarea, PASSFLOAT(range), travelflags, outareas, maxareas);
}

int trap_AAS_AvoidDangerArea(vec3_t srcpos, int srcarea, vec3_t dangerpos, int dangerarea, float range, int travelflags) {
	return syscall(BOTLIB_AAS_AVOIDDANGERAREA, srcpos, srcarea, dangerpos, dangerarea, PASSFLOAT(range), travelflags);
}

int trap_AAS_AlternativeRouteGoals(vec3_t start, vec3_t goal, int travelflags,
	aas_altroutegoal_t* altroutegoals, int maxaltroutegoals,
	int color) {
	return syscall(BOTLIB_AAS_ALTROUTEGOALS, start, goal, travelflags, altroutegoals, maxaltroutegoals, color);
}

void trap_AAS_SetAASBlockingEntity(vec3_t absmin, vec3_t absmax, int blocking) {
	syscall(BOTLIB_AAS_SETAASBLOCKINGENTITY, absmin, absmax, blocking);
}

void trap_AAS_RecordTeamDeathArea(vec3_t srcpos, int srcarea, int team, int teamCount, int travelflags) {
	syscall(BOTLIB_AAS_RECORDTEAMDEATHAREA, srcpos, srcarea, team, teamCount, travelflags);
}
// done.

void trap_EA_Command(int client, char* command) {
	syscall(BOTLIB_EA_COMMAND, client, command);
}

void trap_EA_SelectWeapon(int client, int weapon) {
	syscall(BOTLIB_EA_SELECT_WEAPON, client, weapon);
}

void trap_EA_Talk(int client) {
	syscall(BOTLIB_EA_TALK, client);
}

void trap_EA_Attack(int client) {
	syscall(BOTLIB_EA_ATTACK, client);
}

void trap_EA_Reload(int client) {
	syscall(BOTLIB_EA_RELOAD, client);
}

void trap_EA_Activate(int client) {
	syscall(BOTLIB_EA_USE, client);
}

void trap_EA_Respawn(int client) {
	syscall(BOTLIB_EA_RESPAWN, client);
}

void trap_EA_Jump(int client) {
	syscall(BOTLIB_EA_JUMP, client);
}

void trap_EA_Crouch(int client) {
	syscall(BOTLIB_EA_CROUCH, client);
}

void trap_EA_Walk(int client) {
	syscall(BOTLIB_EA_WALK, client);
}

void trap_EA_MoveLeft(int client) {
	syscall(BOTLIB_EA_MOVE_LEFT, client);
}

void trap_EA_MoveRight(int client) {
	syscall(BOTLIB_EA_MOVE_RIGHT, client);
}

void trap_EA_Move(int client, vec3_t dir, float speed) {
	syscall(BOTLIB_EA_MOVE, client, dir, PASSFLOAT(speed));
}

void trap_EA_View(int client, vec3_t viewangles) {
	syscall(BOTLIB_EA_VIEW, client, viewangles);
}

void trap_EA_GetInput(int client, float thinktime, void /* struct bot_input_s */* input) {
	syscall(BOTLIB_EA_GET_INPUT, client, PASSFLOAT(thinktime), input);
}

void trap_EA_ResetInput(int client, void* init) {
	syscall(BOTLIB_EA_RESET_INPUT, client, init);
}

void trap_EA_Prone(int client) {
	syscall(BOTLIB_EA_PRONE, client);
}

int trap_BotLoadCharacter(char* charfile, int skill) {
	return syscall(BOTLIB_AI_LOAD_CHARACTER, charfile, skill);
}

void trap_BotFreeCharacter(int character) {
	syscall(BOTLIB_AI_FREE_CHARACTER, character);
}

float trap_Characteristic_BFloat(int character, int index, float min, float max) {
	int temp;
	temp = syscall(BOTLIB_AI_CHARACTERISTIC_BFLOAT, character, index, PASSFLOAT(min), PASSFLOAT(max));
	return (*(float*)&temp);
}

void trap_Characteristic_String(int character, int index, char* buf, int size) {
	syscall(BOTLIB_AI_CHARACTERISTIC_STRING, character, index, buf, size);
}

int trap_BotAllocChatState(void) {
	return syscall(BOTLIB_AI_ALLOC_CHAT_STATE);
}

void trap_BotFreeChatState(int handle) {
	syscall(BOTLIB_AI_FREE_CHAT_STATE, handle);
}

void trap_BotInitialChat(int chatstate, char* type, int mcontext, char* var0, char* var1, char* var2, char* var3, char* var4, char* var5, char* var6, char* var7) {
	syscall(BOTLIB_AI_INITIAL_CHAT, chatstate, type, mcontext, var0, var1, var2, var3, var4, var5, var6, var7);
}

int trap_BotLoadChatFile(int chatstate, char* chatfile, char* chatname) {
	return syscall(BOTLIB_AI_LOAD_CHAT_FILE, chatstate, chatfile, chatname);
}

void trap_BotSetChatGender(int chatstate, int gender) {
	syscall(BOTLIB_AI_SET_CHAT_GENDER, chatstate, gender);
}

void trap_BotSetChatName(int chatstate, char* name) {
	syscall(BOTLIB_AI_SET_CHAT_NAME, chatstate, name);
}

void trap_BotResetGoalState(int goalstate) {
	syscall(BOTLIB_AI_RESET_GOAL_STATE, goalstate);
}

void trap_BotResetAvoidGoals(int goalstate) {
	syscall(BOTLIB_AI_RESET_AVOID_GOALS, goalstate);
}

void trap_BotEmptyGoalStack(int goalstate) {
	syscall(BOTLIB_AI_EMPTY_GOAL_STACK, goalstate);
}

void trap_BotDumpAvoidGoals(int goalstate) {
	syscall(BOTLIB_AI_DUMP_AVOID_GOALS, goalstate);
}

void trap_BotDumpGoalStack(int goalstate) {
	syscall(BOTLIB_AI_DUMP_GOAL_STACK, goalstate);
}

int trap_BotTouchingGoal(vec3_t origin, void /* struct bot_goal_s */* goal) {
	return syscall(BOTLIB_AI_TOUCHING_GOAL, origin, goal);
}

void trap_BotUpdateEntityItems(void) {
	syscall(BOTLIB_AI_UPDATE_ENTITY_ITEMS);
}

int trap_BotLoadItemWeights(int goalstate, char* filename) {
	return syscall(BOTLIB_AI_LOAD_ITEM_WEIGHTS, goalstate, filename);
}

int trap_BotAllocGoalState(int state) {
	return syscall(BOTLIB_AI_ALLOC_GOAL_STATE, state);
}

void trap_BotFreeGoalState(int handle) {
	syscall(BOTLIB_AI_FREE_GOAL_STATE, handle);
}

void trap_BotResetMoveState(int movestate) {
	syscall(BOTLIB_AI_RESET_MOVE_STATE, movestate);
}

void trap_BotMoveToGoal(void /* struct bot_moveresult_s */* result, int movestate, void /* struct bot_goal_s */* goal, int travelflags) {
	syscall(BOTLIB_AI_MOVE_TO_GOAL, result, movestate, goal, travelflags);
}

int trap_BotMoveInDirection(int movestate, vec3_t dir, float speed, int type) {
	return syscall(BOTLIB_AI_MOVE_IN_DIRECTION, movestate, dir, PASSFLOAT(speed), type);
}

void trap_BotResetAvoidReach(int movestate) {
	syscall(BOTLIB_AI_RESET_AVOID_REACH, movestate);
}

void trap_BotResetLastAvoidReach(int movestate) {
	syscall(BOTLIB_AI_RESET_LAST_AVOID_REACH, movestate);
}

int trap_BotMovementViewTarget(int movestate, void /* struct bot_goal_s */* goal, int travelflags, float lookahead, vec3_t target) {
	return syscall(BOTLIB_AI_MOVEMENT_VIEW_TARGET, movestate, goal, travelflags, PASSFLOAT(lookahead), target);
}

int trap_BotPredictVisiblePosition(vec3_t origin, int areanum, void /* struct bot_goal_s */* goal, int travelflags, vec3_t target) {
	return syscall(BOTLIB_AI_PREDICT_VISIBLE_POSITION, origin, areanum, goal, travelflags, target);
}

int trap_BotAllocMoveState(void) {
	return syscall(BOTLIB_AI_ALLOC_MOVE_STATE);
}

void trap_BotFreeMoveState(int handle) {
	syscall(BOTLIB_AI_FREE_MOVE_STATE, handle);
}

void trap_BotInitMoveState(int handle, void /* struct bot_initmove_s */* initmove) {
	syscall(BOTLIB_AI_INIT_MOVE_STATE, handle, initmove);
}

// Ridah
// Done.

void trap_BotGetWeaponInfo(int weaponstate, int weapon, void /* struct weaponinfo_s */* weaponinfo) {
	syscall(BOTLIB_AI_GET_WEAPON_INFO, weaponstate, weapon, weaponinfo);
}

int trap_BotLoadWeaponWeights(int weaponstate, char* filename) {
	return syscall(BOTLIB_AI_LOAD_WEAPON_WEIGHTS, weaponstate, filename);
}

int trap_BotAllocWeaponState(void) {
	return syscall(BOTLIB_AI_ALLOC_WEAPON_STATE);
}

void trap_BotFreeWeaponState(int weaponstate) {
	syscall(BOTLIB_AI_FREE_WEAPON_STATE, weaponstate);
}

void trap_BotResetWeaponState(int weaponstate) {
	syscall(BOTLIB_AI_RESET_WEAPON_STATE, weaponstate);
}

void trap_PbStat(int clientNum, char* category, char* values) {
	syscall(PB_STAT_REPORT, clientNum, category, values);
}

