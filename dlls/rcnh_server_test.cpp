// Optional server-side verification hooks. This source compiles to an empty
// translation unit unless the CMake option RCNH_SERVER_TEST_HOOKS is ON.

#if defined(RCNH_SERVER_TEST_HOOKS) && RCNH_SERVER_TEST_HOOKS

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "weapons.h"

static CBasePlayer *RcnhTestPlayer( void )
{
	edict_t *pEdict = g_engfuncs.pfnPEntityOfEntIndex( 1 );
	if ( !pEdict )
		return NULL;
	return (CBasePlayer *)CBasePlayer::Instance( &pEdict->v );
}

static void RcnhTestHiddenPickup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
	{
		RcDbgTrace( "[rcenh_test] hidden_pickup no player\n" );
		return;
	}

	const int iAmmo = CBasePlayer::GetAmmoIndex( "glock" );
	const int iBeforeCount = pPlayer->RcInventoryClassCount( "weapon_glock" );
	const int iBeforeExtra = iAmmo >= 0 ? pPlayer->rcExtraAmmo[iAmmo] : -1;

	if ( iAmmo >= 0 )
		pPlayer->m_rgAmmo[iAmmo] = 1000;	// deliberately above the carry cap for this test

	pPlayer->GiveNamedItem( "weapon_glock", false, true );
	pPlayer->GiveNamedItem( "weapon_glock", false, true );

	RcDbgTrace( "[rcenh_test] hidden_pickup ammoIdx=%d visibleWeaponsBefore=%d visibleWeaponsAfter=%d extraBefore=%d extraAfter=%d\n",
		iAmmo, iBeforeCount, pPlayer->RcInventoryClassCount( "weapon_glock" ),
		iBeforeExtra, iAmmo >= 0 ? pPlayer->rcExtraAmmo[iAmmo] : -1 );
}

static void RcnhTestAmmoOnly_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iAmmo = CBasePlayer::GetAmmoIndex( "glock" );
	const int iBeforeCount = pPlayer->RcInventoryClassCount( "weapon_glock" );
	const int iBeforeExtra = iAmmo >= 0 ? pPlayer->rcExtraAmmo[iAmmo] : -1;

	if ( iAmmo >= 0 )
		pPlayer->m_rgAmmo[iAmmo] = 1000;

	pPlayer->GiveNamedItem( "ammo_glock", false, true );

	RcDbgTrace( "[rcenh_test] ammo_only ammoIdx=%d weaponsBefore=%d weaponsAfter=%d extraBefore=%d extraAfter=%d\n",
		iAmmo, iBeforeCount, pPlayer->RcInventoryClassCount( "weapon_glock" ),
		iBeforeExtra, iAmmo >= 0 ? pPlayer->rcExtraAmmo[iAmmo] : -1 );
}

static void RcnhTestSlots_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iSlots = pPlayer->RcInventoryActiveSlots();
	for ( int i = 1; i <= iSlots; i++ )
		pPlayer->ClearOutSlot( i, 0 );

	int iAdded = 0;
	for ( int i = 1; i <= iSlots + 1; i++ )
	{
		char szName[96];
		snprintf( szName, sizeof( szName ), "inventoryitems/rcenh_test/item_%02d.txt", i );
		if ( pPlayer->AddItemToInventory( MAKE_STRING( szName ), MAKE_STRING( "models/items/rcenh_test.mdl" ), 0 ) )
			iAdded++;
	}

	RcDbgTrace( "[rcenh_test] slots activeSlots=%d addedFromEmpty=%d (expected %d)\n", iSlots, iAdded, iSlots );

	for ( int i = 1; i <= iSlots; i++ )
		pPlayer->ClearOutSlot( i, 0 );
}

static void RcnhTestPullHidden_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iAmmo = CBasePlayer::GetAmmoIndex( "syringe" );
	if ( iAmmo < 0 )
		return;

	pPlayer->m_rgAmmo[iAmmo] = 0;
	pPlayer->rcExtraAmmo[iAmmo] = 1;
	const bool bPulled = pPlayer->RcAmmoPullHidden( iAmmo );

	RcDbgTrace( "[rcenh_test] pull_hidden ammoIdx=%d pulled=%d visible=%d hiddenLeft=%d\n",
		iAmmo, bPulled, pPlayer->m_rgAmmo[iAmmo], pPlayer->rcExtraAmmo[iAmmo] );
}

void RcnhRegisterServerTests( void )
{
	g_engfuncs.pfnAddServerCommand( "rcnh_test_hidden_pickup", RcnhTestHiddenPickup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_ammo_only", RcnhTestAmmoOnly_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_slots", RcnhTestSlots_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_pull_hidden", RcnhTestPullHidden_f );
}

#endif
