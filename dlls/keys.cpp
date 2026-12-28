#include "extdll.h"
#include "util.h"
#include "keys.h"

#if defined(_WIN32)
#include <windows.h>
#endif

static BOOL g_bCoFKeyHeld[256];
static float g_flCoFKeyTapEnd[256];

int KeyState( int vk )
{
	if( vk < 0 || vk > 255 )
		return 0;

#if defined(_WIN32)
	// The retail server polled the Windows key directly.  The client->server
	// bridge can miss a key that was already held when a cutscene began (for
	// example while a map was loading), so keep the original polling path on
	// Windows and use the bridge for the remaining platforms/events.
	if( GetAsyncKeyState( vk ) & 0x8000 )
		return 0x8000;
#endif

	float flLeft = g_flCoFKeyTapEnd[vk] - gpGlobals->time;

	if( g_bCoFKeyHeld[vk] || ( flLeft > 0 && flLeft <= 0.1f ))
		return 0x8000;

	return 0;
}

void KeyCommand( int vk, int down )
{
	if( vk < 0 || vk > 255 )
		return;

	g_bCoFKeyHeld[vk] = down ? TRUE : FALSE;
}

void KeyTap( int vk )
{
	if( vk < 0 || vk > 255 )
		return;

	g_flCoFKeyTapEnd[vk] = gpGlobals->time + 0.1f;
}
