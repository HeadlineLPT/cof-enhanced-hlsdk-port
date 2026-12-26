// Optional server-side verification hooks. This source compiles to an empty
// translation unit unless the CMake option RCNH_SERVER_TEST_HOOKS is ON.

#if defined(RCNH_SERVER_TEST_HOOKS) && RCNH_SERVER_TEST_HOOKS

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "weapons.h"

extern int gmsgAddNote;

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

static void RcnhTestFillInventory_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	static const char *s_scripts[RC_INVENTORY_CAPACITY] =
	{
		"apartmentkey", "backdoorkey", "basementkey", "card", "cassettetape", "cc2carkey",
		"citysewerkey", "classkey", "cleaver", "doorknob", "entrancekey", "exitkey",
		"firekey", "foot", "fsewerkey", "fuse", "gascan", "gatekey1"
	};

	for ( int i = 1; i <= RC_INVENTORY_CAPACITY; i++ )
		pPlayer->ClearOutSlot( i, 0 );

	int iAdded = 0;
	for ( int i = 0; i < RC_INVENTORY_CAPACITY; i++ )
	{
		char szScript[128];
		snprintf( szScript, sizeof( szScript ), "inventoryitems/%s.txt", s_scripts[i] );
		if ( pPlayer->AddItemToInventory( MAKE_STRING( szScript ), MAKE_STRING( "models/items/rcnh_item.mdl" ), MAKE_STRING( "item_key" ) ) )
			iAdded++;
	}

	RcDbgTrace( "[rcenh_test] fill_inventory activeSlots=%d added=%d expected=%d\n", pPlayer->RcInventoryActiveSlots(), iAdded, RC_INVENTORY_ACTIVE_SLOTS );
}

static void RcnhTestCodeNote_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iNote = 12;
	const int iCode = 1234;

	strcpy( pPlayer->documentsstruct[iNote].note1, "rcnhcodetest" );
	strcpy( pPlayer->documentsstruct[iNote].note2, "" );
	strcpy( pPlayer->documentsstruct[iNote].note3, "" );
	strcpy( pPlayer->documentsstruct[iNote].note4, "" );
	strcpy( pPlayer->documentsstruct[iNote].page1, "rcnhcodetest" );
	strcpy( pPlayer->documentsstruct[iNote].page2, "" );
	strcpy( pPlayer->documentsstruct[iNote].page3, "" );
	strcpy( pPlayer->documentsstruct[iNote].page4, "" );
	strcpy( pPlayer->documentsstruct[iNote].turnsound, "notes/note_turn1.wav" );
	strcpy( pPlayer->documentsstruct[iNote].title, "RC test code note" );
	strcpy( pPlayer->documentsstruct[iNote].label, "RC code note" );
	pPlayer->rcDocHidden[iNote] = 1;
	pPlayer->rcDocCode[iNote] = iCode;
	pPlayer->rcDocCodeSource[iNote] = 1;

	MESSAGE_BEGIN( MSG_ONE, gmsgAddNote, NULL, pPlayer->pev );
		WRITE_BYTE( iNote );
		WRITE_BYTE( 1 );
		WRITE_SHORT( iCode );
		WRITE_BYTE( 1 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].note1 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].note2 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].note3 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].note4 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].page1 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].page2 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].page3 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].page4 );
		WRITE_STRING( pPlayer->documentsstruct[iNote].turnsound );
		WRITE_STRING( pPlayer->documentsstruct[iNote].title );
		WRITE_STRING( pPlayer->documentsstruct[iNote].label );
	MESSAGE_END();

	RcDbgTrace( "[rcenh_test] code_note slot=%d hidden=1 code=%d source=1 note1='%s'\n", iNote, iCode, pPlayer->documentsstruct[iNote].note1 );
}

void RcnhRegisterServerTests( void )
{
	g_engfuncs.pfnAddServerCommand( "rcnh_test_hidden_pickup", RcnhTestHiddenPickup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_ammo_only", RcnhTestAmmoOnly_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_slots", RcnhTestSlots_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_pull_hidden", RcnhTestPullHidden_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_fill_inventory", RcnhTestFillInventory_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_code_note", RcnhTestCodeNote_f );
}

#endif
