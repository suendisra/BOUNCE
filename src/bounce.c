/**
  @file     bounce.c
  @brief    Source file for OpenGL BOUNCE demo
*/
#include "bounce.h"
#include "resource.h"

#include <util-file.h>
#include <util-str.h>
#include <ogl-std.h>
#include <win-std.h>

#define APP_COPYRIGHT   L"© 2026"
#define APP_PATH_DAT    L"bounce.dat"
#define APP_SCALE       0.96
#define APP_TITLE       L"BOUNCE"
#define APP_VERSION     L"0.0.0"

static BENCH    bench = {0};

// static prototypes
static void Run(void);
static BOOL Start(void);
static void Stop(void);

/* WinMain */
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, LPWSTR cmd, int show)
{
    long    dim = 0;
    wchar_t title[STR_SMALL] = {0};

    // create an almost full-sized window
    WinInit(instance, previous, cmd, show);
    dim = (long)(APP_SCALE * min(win.client.cx, win.client.cy));
    QuadCentered(win.client.mx, win.client.my, dim, dim, &wnd.client);

    StrFormat(title, sizeof(title), L"%s %s", APP_TITLE, APP_VERSION);
    if(Window(title, wnd.client, NULL, &wnd))
    {
        WindowConfig(Start, Run, Stop, &wnd);
        WindowPeek(&app.over, &wnd);
        WindowIcon(IDI_BOUNCE, &wnd);
        Loop(wnd);
    }

    return(0);
}

/* perform game algorithm */
static void Run(void)
{
    Draw();
    Update();
    Benchmark(&bench);
}

/* initialize the game and all the necessary resources */
static BOOL Start(void)
{
    BOOL    success = FALSE;

    // set up graphics, audio, and bluetooth
    if(Graphics(TRUE))
    {
        // TODO - load up the logic if necessary
        success = TRUE;
    }

    return(success);
}

/* perform demo cleanup */
static void Stop(void)
{
    Graphics(FALSE);
    WindowKill(&wnd);
}
