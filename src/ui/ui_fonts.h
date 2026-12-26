/*
Font set selection, shared by the UI and cgame modules.

The engine loads pre-rendered fonts from fonts/<name>_<pointSize>.dat
(see Tools/make_fonts.py). ui_fontSet adds a prefix to <name>, and tall
screens use files rendered at twice the point size when they exist.
*/
#ifndef UI_FONTS_H
#define UI_FONTS_H

#define FONT_SET_MAXLEN		8		// glyph shader names are limited to 31 chars
#define FONT_HD_HEIGHT		1000	// screen height that switches to the 2x files
#define ENGINE_MAX_FONTS	10		// renderer limit, reset on vid_restart / map load

// the engine silently ignores missing fonts, so look before registering
static qboolean Font_FileExists(const char* name, int size) {
	fileHandle_t f;
	int len = trap_FS_FOpenFile(va("fonts/%s_%i.dat", name, size), &f, FS_READ);

	if (f) {
		trap_FS_FCloseFile(f);
	}
	return len == sizeof(fontInfo_t) ? qtrue : qfalse;
}

// key receives "name_size" of the file that was picked
static void Font_Register(const char* face, int size, int vidHeight, fontInfo_t* font, char* key, int keySize) {
	char set[32], name[64];
	char setName[64];
	int i, len, pointSize = size;
	qboolean hd = vidHeight >= FONT_HD_HEIGHT ? qtrue : qfalse;

	trap_Cvar_VariableStringBuffer("ui_fontSet", set, sizeof(set));

	// letters and digits only, it becomes part of a file name
	len = strlen(set);
	for (i = 0; i < len; i++) {
		if (!((set[i] >= 'a' && set[i] <= 'z') || (set[i] >= 'A' && set[i] <= 'Z') || (set[i] >= '0' && set[i] <= '9'))) {
			break;
		}
	}
	if (i != len || len > FONT_SET_MAXLEN) {
		Com_Printf("ui_fontSet: '%s' ignored, use at most %i letters and digits\n", set, FONT_SET_MAXLEN);
		len = 0;
	}

	Q_strncpyz(name, face, sizeof(name));

	if (len) {
		Com_sprintf(setName, sizeof(setName), "%s_%s", set, face);
		if (hd && Font_FileExists(setName, size * 2)) {
			Q_strncpyz(name, setName, sizeof(name));
			pointSize = size * 2;
		}
		else if (Font_FileExists(setName, size)) {
			Q_strncpyz(name, setName, sizeof(name));
		}
		else {
			Com_Printf("ui_fontSet: fonts/%s_%i.dat not found, using the default\n", setName, size);
			len = 0;
		}
	}
	if (!len && hd && Font_FileExists(face, size * 2)) {
		pointSize = size * 2;
	}

	trap_R_RegisterFont(name, pointSize, font);

	if (key) {
		Com_sprintf(key, keySize, "%s_%i", name, pointSize);
	}
}

#endif
