/* See LICENSE file for copyright and license details. */

#include <X11/XF86keysym.h>

/* appearance */
static const unsigned int borderpx  = 3;        /* border pixel of windows */
static const unsigned int gappih    = 12;       /* horiz inner gap between windows */
static const unsigned int gappiv    = 12;       /* vert inner gap between windows */
static const unsigned int gappoh    = 16;       /* horiz outer gap between windows and screen edge */
static const unsigned int gappov    = 16;       /* vert outer gap between windows and screen edge */
static const int smartgaps          = 0;        /* 1 means no outer gap when there is only one window */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const int user_bh            = 8;        /* 2 is the default spacing around the bar's font */
static const char *fonts[]          = { "DejaVu Sans Mono:size=14" };
static const char dmenufont[]       = "DejaVu Sans Mono:size=14";
static const char col_gray1[]       = "#121118"; /* bar background, as in st */
static const char col_gray2[]       = "#5c5a6e"; /* unfocused border, purple-grey as in st */
static const char col_gray3[]       = "#bbbbbb";
static const char col_gray4[]       = "#eeeeee";
static const char col_gray5[]       = "#777777";
static const char col_purple[]      = "#a36db3"; /* selected tag and focused border, as in st */
static const char *colors[][3]      = {
	/*                   fg         bg         border   */
	[SchemeNorm]     = { col_gray3, col_gray1, col_gray2 },
	[SchemeSel]      = { col_gray1, col_purple, col_purple },
	[SchemeOcc]      = { col_gray4, col_gray1, col_gray2 }, /* tags with windows */
	[SchemeEmpty]    = { col_gray5, col_gray1, col_gray2 }, /* empty tags */
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class                    instance                   title  tags mask  iscentered  isfloating  monitor  resizehints  border width */
	{ "Gimp",                  NULL,                      NULL,  0,         0,          1,          -1,      0,           -1 },
	{ "com.mojang.minecraft",  NULL,                      NULL,  0,         0,          0,          -1,      0,           0 },
	{ NULL,                    "pavucontrol",             NULL,  0,         1,          1,          -1,      0,           -1 },
	{ NULL,                    "xdg-desktop-portal-gtk",  NULL,  0,         1,          1,          -1,      0,           -1 },
	{ NULL,                    "nsxiv",                   NULL,  0,         1,          1,          -1,      0,           -1 },
	{ "mpv",                   NULL,                      NULL,  0,         0,          0,          -1,      1,           -1 },
};

/* layout(s) */
static const float mfact     = 0.50; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 0;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* volume commands; afterwards poke barstatus so the bar updates right away */
#define BARREFRESH "; kill -USR1 $(cat \"$XDG_RUNTIME_DIR/barstatus.pid\")"
#define VOLUP      SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +5%" BARREFRESH)
#define VOLDOWN    SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -5%" BARREFRESH)
#define VOLMUTE    SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle" BARREFRESH)

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "/home/bator/.local/bin/dmenu_apps", "-m", dmenumon, "-fn", dmenufont, "-nb", col_gray1, "-nf", col_gray3, "-sb", col_purple, "-sf", col_gray1, NULL };
static const char *termcmd[]  = { "st", NULL };
static const char *filecmd[]  = { "thunar", NULL };

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_e,      spawn,          {.v = filecmd } },
	{ MODKEY,                       XK_w,      spawn,          SHCMD("$HOME/.local/bin/wallcycle") },
	{ MODKEY,                       XK_F11,    spawn,          SHCMD("$HOME/.local/bin/webcam") },
	{ MODKEY,                       XK_q,      killclient,     {0} },
	{ MODKEY|ShiftMask,             XK_q,      spawn,          SHCMD("$HOME/.local/bin/forcekill") }, /* SIGKILL the window's process */
	{ MODKEY|ShiftMask,             XK_x,      quit,           {0} },
	{ MODKEY|ShiftMask,             XK_r,      quit,           {.i = 1} }, /* restart */
	{ MODKEY,                       XK_d,      spawn,          {.v = dmenucmd } },
	{ MODKEY,                       XK_j,      zoom,           {0} },
	{ MODKEY,                       XK_o,      incnmaster,     {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_o,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_Left,   focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_Up,     focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_Right,  focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_Down,   focusstack,     {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_Left,   setmfact,       {.f = -0.02} },
	{ MODKEY|ShiftMask,             XK_Right,  setmfact,       {.f = +0.02} },
	{ MODKEY|ShiftMask,             XK_Up,     setcfact,       {.f = -0.10} },
	{ MODKEY|ShiftMask,             XK_Down,   setcfact,       {.f = +0.10} },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_Tab,    cycleview,      {0} },
	{ MODKEY|ShiftMask,             XK_Tab,    cycleview,      {1} },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)

	/* multimedia keys */
	{ 0, XF86XK_AudioRaiseVolume,  spawn, VOLUP },
	{ 0, XF86XK_AudioLowerVolume,  spawn, VOLDOWN },
	{ 0, XF86XK_AudioMute,         spawn, VOLMUTE },
	{ 0, XF86XK_AudioMicMute,      spawn, SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },
	{ 0, XF86XK_AudioNext,         spawn, SHCMD("$HOME/.local/bin/mpris next") },
	{ 0, XF86XK_AudioPause,        spawn, SHCMD("$HOME/.local/bin/mpris play-pause") },
	{ 0, XF86XK_AudioPlay,         spawn, SHCMD("$HOME/.local/bin/mpris play-pause") },
	{ 0, XF86XK_AudioPrev,         spawn, SHCMD("$HOME/.local/bin/mpris previous") },
	/* numpad; dwm reads the NumLock-off keysym, so 7 is KP_Home and 9 is KP_Prior */
	{ MODKEY, XK_KP_Enter,         spawn, SHCMD("$HOME/.local/bin/mpris play-pause") },
	{ MODKEY, XK_KP_Add,           spawn, VOLUP },
	{ MODKEY, XK_KP_Subtract,      spawn, VOLDOWN },
	{ MODKEY, XK_KP_Home,          spawn, SHCMD("$HOME/.local/bin/mpris previous") },
	{ MODKEY, XK_KP_Prior,         spawn, SHCMD("$HOME/.local/bin/mpris next") },
	{ 0,      XK_Print,            spawn, SHCMD("$HOME/.local/bin/qscreen") },     /* region to clipboard */
	{ MODKEY, XK_Print,            spawn, SHCMD("$HOME/.local/bin/screenshot") },  /* region to file and clipboard */
	{ MODKEY, XK_p,                spawn, SHCMD("$HOME/.local/bin/colorpick") },   /* clicked pixel hex to clipboard */
	{ MODKEY|ShiftMask, XK_Print, spawn, SHCMD("$HOME/.local/bin/screenshot full") }, /* whole screen to file and clipboard */
	{ ShiftMask, XK_Print,         spawn, SHCMD("$HOME/.local/bin/screenshot full") }, /* whole screen to file and clipboard */
};
