// G_ functions reconstructed from the N!tmod 2.3.5 qagame binary. Included at the end of g_local.h.

// trace and world helpers
void		G_TempTraceIgnoreBodies(void);
int			G_GentitiesAvailable(void);
gentity_t*	G_FindMissileBis(gentity_t* from, int weapon);
void		G_TestEntityDropToFloor(gentity_t* ent, float maxDrop);
void		G_TestEntityMoveTowardsPos(gentity_t* ent, const vec3_t pos);
void		G_RailBox(const vec3_t origin, const vec3_t mins, const vec3_t maxs, const vec3_t color, int index);
void		G_RemoveConfigstringIndex(const char* value, int start, int max);
void		G_InitRemappedShaders(void);

// players and teams
void		G_TeamCountPlayers(void);
int			G_ClassCount(gentity_t* ent, int playerClass);
int			G_GetEnemyPosition(gentity_t* ent, gentity_t* other);
void		G_UpdateKillingSpreeForMapEnd(gentity_t* ent);
void		G_ReassignSkillLevel(skillType_t skill);
void		G_removeSpecInvite(int team);
qboolean	G_WeaponCanGib(int mod);

// XP, sprees and other gameplay
void		G_InitTempTraceIgnoreEnts(void);
void		G_SetIdentifyClient(gentity_t* ent);
qboolean	G_DragCorpse(gentity_t* dragger, gentity_t* body);
void		G_PrintBanners(void);
void		G_UpdateKillingSpree(gentity_t* ent, gentity_t* attacker, qboolean died);
void		G_ResetXP(gentity_t* ent);
void		G_ClearXP(void);
qboolean	G_LoseSkillPointsExt(gentity_t* ent, skillType_t skill, float points);

// goomba stomping, class and uniform stealing
void		G_FallDamage(gentity_t* ent, int event);
void		G_AddClassSpecificTools(gclient_t* client);
void		G_ClassSteal_RemoveTools(gclient_t* client);
qboolean	G_ClassSteal(gentity_t* ent, gentity_t* body);
qboolean	G_UniformSteal_2(gentity_t* ent, gentity_t* victim);

// messages and sounds
void		G_HQSay(gentity_t* other, int color, const char* name, const char* message);
void		G_SendVoiceChat(int clientNum, const char* id);
void		G_ClientSound(gentity_t* ent, int soundIndex);
void		G_EntitySound(gentity_t* ent, const char* sound, int volume);
void		G_EntitySoundNoCut(gentity_t* ent, const char* sound, int volume);

// time and hashing; the returned strings are reused by the next call
int			G_ConvertQtime(const qtime_t* qt);
int			G_GetCurrentTime(void);
const char*	G_GetDateAndTime(void);
const char*	G_GetDateAndTimeFileName(void);
const char*	G_GetRealTime(void);
const char*	G_SHA1(const char* string);
