// Compile-time ABI contract for the CoF:Enhanced 0.4.0-test4 host.
// This file has no gameplay code. It exists so a changed SDK or host header
// fails the build instead of failing later at entity or PMove boundaries.

#include <cstddef>
#include "extdll.h"
#include "entity_state.h"
#include "pm_defs.h"

#if !defined(COF_ENHANCED_ABI) || !COF_ENHANCED_ABI
#error "cof_enhanced_abi_fixture.cpp must be compiled with COF_ENHANCED_ABI=1"
#endif

static_assert( sizeof( entvars_t ) == 680, "Enhanced entvars_t must be 680 bytes" );
static_assert( offsetof( entvars_t, light_level ) == 292, "entvars light_level offset" );
static_assert( offsetof( entvars_t, sequence ) == 300, "entvars sequence offset" );
static_assert( offsetof( entvars_t, health ) == 356, "entvars health offset" );
static_assert( offsetof( entvars_t, iuser1 ) == 584, "entvars iuser1 offset" );
static_assert( offsetof( entvars_t, euser4 ) == 676, "entvars euser4 offset" );

static_assert( sizeof( edict_t ) == 812, "Enhanced edict_t stride must be 0x32C" );
static_assert( offsetof( edict_t, v ) == 128, "edict_t::v offset" );

static_assert( sizeof( usercmd_t ) == 52, "Enhanced native usercmd_t must be 52 bytes" );
static_assert( offsetof( usercmd_t, buttons ) == 30, "usercmd buttons offset" );
static_assert( offsetof( usercmd_t, weaponselect ) == 33, "usercmd weaponselect offset" );

// These are the offsets presented to a game DLL while -cof-pmove-legacy is active.
static_assert( offsetof( playermove_t, numtouch ) == 283792, "legacy PMove numtouch offset" );
static_assert( offsetof( playermove_t, PM_Info_ValueForKey ) == 324952, "legacy PMove info callback offset" );
static_assert( offsetof( playermove_t, PM_PlayerTrace ) == 324996, "legacy PMove trace callback offset" );
static_assert( offsetof( playermove_t, memfgets ) == 325040, "legacy PMove memfgets offset" );
static_assert( offsetof( playermove_t, runfuncs ) == 325044, "legacy PMove runfuncs offset" );
static_assert( sizeof( playermove_t ) == 325076, "legacy PMove view size" );

static_assert( sizeof( clientdata_t ) == 476, "Enhanced clientdata_t must be 476 bytes" );
static_assert( sizeof( weapon_data_t ) == 88, "Enhanced weapon_data_t must be 88 bytes" );
static_assert( sizeof( local_state_t ) == 6448, "Enhanced local_state_t must be 6448 bytes" );
