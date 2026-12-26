#pragma once
#if !defined(CLIENT_PORT_H)
#define CLIENT_PORT_H

#include "../dlls/port.h"
#include "../dlls/keys.h"

// Avoid colliding with winuser.h's ClientKeyState added in newer Windows SDKs.
// Call sites use this name directly; do not macro-rename GetAsyncKeyState,
// because winuser.h would then declare the renamed function with its own type.
int RcClientKeyState( int vk );
void ClientKeyEvent( int down, int keynum );

void InitClientKeys( void );


#endif
