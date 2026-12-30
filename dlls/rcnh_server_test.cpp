// Optional server-side verification hooks. This source compiles to an empty
// translation unit unless the CMake option RCNH_SERVER_TEST_HOOKS is ON.

#if defined(RCNH_SERVER_TEST_HOOKS) && RCNH_SERVER_TEST_HOOKS

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "weapons.h"
#include <stdlib.h>

extern int gmsgAddNote;
extern int gmsgSaveLoad;

static CBasePlayer *RcnhTestPlayer( void )
{
	edict_t *pEdict = g_engfuncs.pfnPEntityOfEntIndex( 1 );
	if ( !pEdict )
		return NULL;
	return (CBasePlayer *)CBasePlayer::Instance( &pEdict->v );
}

static void RcnhTestHiddenReport_f( void );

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
		pPlayer->m_rgAmmo[iAmmo] = 150;	// single-player Glock carry cap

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

static CBasePlayerWeapon *RcnhTestFindWeapon( CBasePlayer *pPlayer, const char *pszClass )
{
	if ( !pPlayer )
		return NULL;

	for ( int i = 0; i < MAX_ITEM_TYPES; i++ )
	{
		for ( CBasePlayerItem *pItem = pPlayer->m_rgpPlayerItems[i]; pItem; pItem = pItem->m_pNext )
		{
			if ( FClassnameIs( pItem->pev, pszClass ) )
				return (CBasePlayerWeapon *)pItem;
		}
	}
	return NULL;
}

static CBasePlayerWeapon *RcnhTestNthWeapon( CBasePlayer *pPlayer, const char *pszClass, int iWant )
{
	if ( !pPlayer )
		return NULL;

	int iSeen = 0;
	for ( int i = 0; i < MAX_ITEM_TYPES; i++ )
	{
		for ( CBasePlayerItem *pItem = pPlayer->m_rgpPlayerItems[i]; pItem; pItem = pItem->m_pNext )
		{
			if ( !FClassnameIs( pItem->pev, pszClass ) )
				continue;
			if ( iSeen == iWant )
				return (CBasePlayerWeapon *)pItem;
			iSeen++;
		}
	}
	return NULL;
}

// Simulates a Phase-5-era visible duplicate copy for the migration and
// multi-copy HUD tests. The current pickup path itself no longer creates
// visible duplicates; it stores them in the hidden counter.
static void RcnhTestLegacyDuplicate_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	CBasePlayerWeapon *pOriginal = RcnhTestFindWeapon( pPlayer, "weapon_glock" );
	if ( !pOriginal )
	{
		RcDbgTrace( "[rcenh_test] legacy_duplicate no original weapon_glock\n" );
		return;
	}

	int iFreeSlot = 0;
	for ( int i = RC_INVENTORY_LEGACY_SLOTS + 1; i <= pPlayer->RcInventoryActiveSlots(); i++ )
	{
		if ( pPlayer->IsSlotFree( pPlayer->RcInventorySlot( i ) ) )
		{
			iFreeSlot = i;
			break;
		}
	}
	if ( !iFreeSlot )
	{
		RcDbgTrace( "[rcenh_test] legacy_duplicate no free extra slot\n" );
		return;
	}

	CBaseEntity *pEntity = CBaseEntity::Create( (char *)"weapon_glock", pPlayer->pev->origin + Vector( 1024, 0, 0 ), pPlayer->pev->angles, pPlayer->edict() );
	if ( !pEntity )
		return;

	CBasePlayerWeapon *pCopy = (CBasePlayerWeapon *)pEntity;
	pCopy->SetTouch( NULL );
	pCopy->AddToPlayer( pPlayer );
	pCopy->script = pOriginal->script;
	pCopy->pev->model = pOriginal->pev->model;
	pCopy->slotnumber = iFreeSlot;
	pCopy->m_iClip = 4;
	pOriginal->m_iClip = 13;

	pCopy->m_pNext = pPlayer->m_rgpPlayerItems[pCopy->iItemSlot()];
	pPlayer->m_rgpPlayerItems[pCopy->iItemSlot()] = pCopy;
	pPlayer->RcInventorySlot( iFreeSlot ) = pOriginal->script;
	pPlayer->RcInventoryModel( iFreeSlot ) = pOriginal->pev->model;
	pPlayer->RcInventoryClassname( iFreeSlot ) = pCopy->pev->classname;

	pPlayer->InventoryMessage( iFreeSlot, pPlayer->RcInventorySlot( iFreeSlot ), 0 );

	RcDbgTrace( "[rcenh_test] legacy_duplicate created class=weapon_glock slot=%d originalClip=%d copyClip=%d classCount=%d\n",
		iFreeSlot, pOriginal->m_iClip, pCopy->m_iClip, pPlayer->RcInventoryClassCount( "weapon_glock" ) );
}

static void RcnhTestLegacyCollapse_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iAmmo = CBasePlayer::GetAmmoIndex( "glock" );
	const int iBeforeCount = pPlayer->RcInventoryClassCount( "weapon_glock" );
	const int iBeforeExtra = iAmmo >= 0 ? pPlayer->rcExtraAmmo[iAmmo] : -1;

	pPlayer->RcCollapseLegacyDuplicates();

	RcDbgTrace( "[rcenh_test] legacy_collapse visibleWeaponsBefore=%d after=%d extraBefore=%d after=%d\n",
		iBeforeCount, pPlayer->RcInventoryClassCount( "weapon_glock" ), iBeforeExtra, iAmmo >= 0 ? pPlayer->rcExtraAmmo[iAmmo] : -1 );
}

static void RcnhTestShowGlock0_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pWeapon = RcnhTestNthWeapon( pPlayer, "weapon_glock", 0 );
	if ( !pWeapon )
		return;
	pPlayer->SwitchWeapon( pWeapon );
	RcDbgTrace( "[rcenh_test] show_glock index=0 slot=%d clip=%d hidden=%d reserve=%d\n",
		pWeapon->slotnumber, pWeapon->m_iClip, pPlayer->rcExtraAmmo[CBasePlayer::GetAmmoIndex( "glock" )], pPlayer->m_rgAmmo[CBasePlayer::GetAmmoIndex( "glock" )] );
}

static void RcnhTestShowGlock1_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pWeapon = RcnhTestNthWeapon( pPlayer, "weapon_glock", 1 );
	if ( !pWeapon )
		return;
	pPlayer->SwitchWeapon( pWeapon );
	RcDbgTrace( "[rcenh_test] show_glock index=1 slot=%d clip=%d hidden=%d reserve=%d\n",
		pWeapon->slotnumber, pWeapon->m_iClip, pPlayer->rcExtraAmmo[CBasePlayer::GetAmmoIndex( "glock" )], pPlayer->m_rgAmmo[CBasePlayer::GetAmmoIndex( "glock" )] );
}

static void RcnhTestGlockSetup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_glock" );
	if ( !pWeapon )
		return;

	const int iAmmo = CBasePlayer::GetAmmoIndex( "glock" );
	pPlayer->m_rgAmmo[iAmmo] = 150;
	pPlayer->rcExtraAmmo[iAmmo] = 1;
	pWeapon->m_iClip = pWeapon->iMaxClip() - 3;
	pWeapon->m_fInReload = 0;
	pPlayer->SwitchWeapon( pWeapon );

	RcDbgTrace( "[rcenh_test] glock_reload_setup clip=%d maxClip=%d reserve=%d hidden=%d active='%s'\n",
		pWeapon->m_iClip, pWeapon->iMaxClip(), pPlayer->m_rgAmmo[iAmmo], pPlayer->rcExtraAmmo[iAmmo],
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)" );
}

static void RcnhTestGlockReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_glock" );
	if ( !pWeapon )
		return;
	const int iAmmo = CBasePlayer::GetAmmoIndex( "glock" );
	RcDbgTrace( "[rcenh_test] glock_reload_report clip=%d maxClip=%d reserve=%d hidden=%d active='%s' inReload=%d\n",
		pWeapon->m_iClip, pWeapon->iMaxClip(), pPlayer->m_rgAmmo[iAmmo], pPlayer->rcExtraAmmo[iAmmo],
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)", pWeapon->m_fInReload );
}

static void RcnhTestShotgunSetup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_shotgun" );
	if ( !pWeapon )
	{
		pPlayer->GiveNamedItem( "weapon_shotgun", false, true );
		pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_shotgun" );
	}
	if ( !pWeapon )
		return;

	const int iAmmo = pWeapon->m_iPrimaryAmmoType;
	pPlayer->m_rgAmmo[iAmmo] = 1;
	pPlayer->rcExtraAmmo[iAmmo] = 1;
	pWeapon->m_iClip = 0;
	pWeapon->m_fInReload = 0;
	pPlayer->SwitchWeapon( pWeapon );

	RcDbgTrace( "[rcenh_test] shotgun_reload_setup clip=%d maxClip=%d reserve=%d hidden=%d active='%s'\n",
		pWeapon->m_iClip, pWeapon->iMaxClip(), pPlayer->m_rgAmmo[iAmmo], pPlayer->rcExtraAmmo[iAmmo],
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)" );
}

static void RcnhTestShotgunReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_shotgun" );
	if ( !pWeapon )
		return;
	const int iAmmo = pWeapon->m_iPrimaryAmmoType;
	RcDbgTrace( "[rcenh_test] shotgun_reload_report clip=%d maxClip=%d reserve=%d hidden=%d active='%s' inReload=%d\n",
		pWeapon->m_iClip, pWeapon->iMaxClip(), pPlayer->m_rgAmmo[iAmmo], pPlayer->rcExtraAmmo[iAmmo],
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)", pWeapon->m_fInReload );
}

static void RcnhTestSendSaveLoad( int iMode, const char *pszLabel )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	MESSAGE_BEGIN( MSG_ONE, gmsgSaveLoad, NULL, pPlayer->pev );
		WRITE_BYTE( iMode );
		if ( !iMode )
			WRITE_STRING( pszLabel ? pszLabel : "Unknown area" );
	MESSAGE_END();

	RcDbgTrace( "[rcenh_test] save_load_ui mode=%d label='%s' map='%s'\n", iMode,
		pszLabel ? pszLabel : "", STRING( gpGlobals->mapname ));
}

static void RcnhTestTapeSaveUi_f( void )
{
	RcnhTestSendSaveLoad( 0, "Saxon Avenue" );
}

static void RcnhTestTapeLoadUi_f( void )
{
	RcnhTestSendSaveLoad( 1, NULL );
}

static void RcnhTestSaveStateReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	int iOccupied = 0;
	for ( int i = 1; i <= pPlayer->RcInventoryActiveSlots(); i++ )
	{
		if ( !pPlayer->IsSlotFree( pPlayer->RcInventorySlot( i ) ) )
			iOccupied++;
	}

	const int iGlock = CBasePlayer::GetAmmoIndex( "glock" );
	const int iSyringe = CBasePlayer::GetAmmoIndex( "syringe" );
	const int iFlare = CBasePlayer::GetAmmoIndex( "flare" );

	RcDbgTrace( "[rcenh_test] save_state map='%s' activeSlots=%d occupied=%d note12Hidden=%d note12Code=%d note12Src=%d hiddenGlock=%d hiddenSyringe=%d hiddenFlare=%d glockReserve=%d\n",
		STRING( gpGlobals->mapname ), pPlayer->RcInventoryActiveSlots(), iOccupied,
		pPlayer->rcDocHidden[12], pPlayer->rcDocCode[12], pPlayer->rcDocCodeSource[12],
		iGlock >= 0 ? pPlayer->rcExtraAmmo[iGlock] : -1,
		iSyringe >= 0 ? pPlayer->rcExtraAmmo[iSyringe] : -1,
		iFlare >= 0 ? pPlayer->rcExtraAmmo[iFlare] : -1,
		iGlock >= 0 ? pPlayer->m_rgAmmo[iGlock] : -1 );
}

static void RcnhTestDualWieldGlocks_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	int iFirst = 0, iSecond = 0;

	for ( int i = 1; i <= pPlayer->RcInventoryActiveSlots(); i++ )
	{
		if ( pPlayer->IsSlotFree( pPlayer->RcInventorySlot( i ) ) )
			continue;

		const char *pszClass = pPlayer->GetDescriptionFromItem( "classname", (char *)STRING( pPlayer->RcInventorySlot( i ) ) );
		if ( pszClass && !strcmp( pszClass, "weapon_glock" ) )
		{
			if ( !iFirst )
				iFirst = i;
			else if ( !iSecond )
				iSecond = i;
		}
	}

	if ( iFirst && iSecond )
	{
		pPlayer->DualWield( iFirst, iSecond );
		RcDbgTrace( "[rcenh_test] dualwield_glocks slots=%d,%d\n", iFirst, iSecond );
	}
	else
	{
		RcDbgTrace( "[rcenh_test] dualwield_glocks missing slots first=%d second=%d\n", iFirst, iSecond );
	}
}

static const char *RcnhTestWeaponClass( int iWeaponID )
{
	switch ( iWeaponID )
	{
	case 3:
		return "weapon_glock";
	case 6:
		return "weapon_switchblade";
	case 7:
		return "weapon_p345";
	case 14:
		return "weapon_tmp";
	case 19:
		return "weapon_vp70";
	case 21:
		return "weapon_revolver";
	}
	return NULL;
}

static const char *RcnhTestWeaponAmmo( int iWeaponID )
{
	switch ( iWeaponID )
	{
	case 3:
		return "glock";
	case 7:
		return "p345";
	case 14:
		return "tmp";
	case 19:
		return "vp70";
	case 21:
		return "357";
	}
	return NULL;
}

static void RcnhTestDualSetup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iLeft = atoi( g_engfuncs.pfnCmd_Argv( 1 ) );
	const int iRight = atoi( g_engfuncs.pfnCmd_Argv( 2 ) );
	const char *pszLeft = RcnhTestWeaponClass( iLeft );
	const char *pszRight = RcnhTestWeaponClass( iRight );

	if ( !pszLeft || !pszRight )
	{
		RcDbgTrace( "[rcenh_test] dual_setup unsupported ids=%d,%d\n", iLeft, iRight );
		return;
	}

	if ( !RcnhTestFindWeapon( pPlayer, pszLeft ) )
		pPlayer->GiveNamedItem( pszLeft, false, true );
	if ( !RcnhTestFindWeapon( pPlayer, pszRight ) )
		pPlayer->GiveNamedItem( pszRight, false, true );

	pPlayer->GiveDualWeapon( iLeft, iRight );
	CBasePlayerWeapon *pDual = RcnhTestFindWeapon( pPlayer, "weapon_dualweapon" );
	if ( pDual && pPlayer->m_pActiveItem != pDual )
		pPlayer->SwitchWeapon( pDual );

	RcDbgTrace( "[rcenh_test] dual_setup ids=%d,%d dual=%d active='%s'\n", iLeft, iRight, pDual != NULL,
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)" );
}

static void RcnhTestSetPool( CBasePlayer *pPlayer, int iWeaponID, int iReserve, int iHidden )
{
	const char *pszAmmo = RcnhTestWeaponAmmo( iWeaponID );
	const int iAmmo = pszAmmo ? CBasePlayer::GetAmmoIndex( pszAmmo ) : -1;
	if ( pPlayer && iAmmo >= 0 && iAmmo < MAX_AMMO_SLOTS )
	{
		pPlayer->m_rgAmmo[iAmmo] = iReserve;
		pPlayer->rcExtraAmmo[iAmmo] = iHidden;
	}
}

static void RcnhTestDualSet_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pDual = RcnhTestFindWeapon( pPlayer, "weapon_dualweapon" );
	if ( !pPlayer || !pDual )
	{
		RcDbgTrace( "[rcenh_test] dual_set missing dual\n" );
		return;
	}

	if ( pPlayer->m_pActiveItem != pDual )
	{
		RcDbgTrace( "[rcenh_test] dual_set inactive active='%s'\n",
			pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)" );
		return;
	}

	CDualWeapon *pWeapon = GetClassPtr( (CDualWeapon *)pDual->pev );
	const int iLeftClip = atoi( g_engfuncs.pfnCmd_Argv( 1 ) );
	const int iRightClip = atoi( g_engfuncs.pfnCmd_Argv( 2 ) );
	const int iLeftReserve = atoi( g_engfuncs.pfnCmd_Argv( 3 ) );
	const int iLeftHidden = atoi( g_engfuncs.pfnCmd_Argv( 4 ) );
	const int iRightReserve = atoi( g_engfuncs.pfnCmd_Argv( 5 ) );
	const int iRightHidden = atoi( g_engfuncs.pfnCmd_Argv( 6 ) );

	pWeapon->SetThink( NULL );
	pWeapon->m_fInReload = 0;
	pWeapon->m_flNextPrimaryAttack = 0;
	pWeapon->m_flNextSecondaryAttack = 0;
	pWeapon->m_flTimeWeaponIdle = 0;
	pPlayer->m_flNextAttack = 0;
	pPlayer->pev->button = 0;

	pPlayer->m_iDualWeaponLeftAmmo = iLeftClip;
	pPlayer->m_iDualWeaponRightAmmo = iRightClip;
	pWeapon->UpdateWeaponAmmo();

	RcnhTestSetPool( pPlayer, pWeapon->m_iLeftWeaponID, iLeftReserve, iLeftHidden );
	RcnhTestSetPool( pPlayer, pWeapon->m_iRightWeaponID, iRightReserve, iRightHidden );
	pPlayer->TabulateAmmo();

	RcDbgTrace( "[rcenh_test] dual_set ids=%d,%d hand=%d/%d reserve=%d/%d hidden=%d/%d\n",
		pWeapon->m_iLeftWeaponID, pWeapon->m_iRightWeaponID,
		pPlayer->m_iDualWeaponLeftAmmo, pPlayer->m_iDualWeaponRightAmmo,
		iLeftReserve, iRightReserve, iLeftHidden, iRightHidden );
}

static void RcnhTestDualAction_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pDual = RcnhTestFindWeapon( pPlayer, "weapon_dualweapon" );
	if ( !pPlayer || !pDual || pPlayer->m_pActiveItem != pDual )
	{
		RcDbgTrace( "[rcenh_test] dual_action missing/inactive dual\n" );
		return;
	}

	const char *pszAction = g_engfuncs.pfnCmd_Argv( 1 );
	int iButton = 0;
	if ( pszAction && !strcmp( pszAction, "reload" ) )
		iButton = IN_RELOAD;
	else if ( pszAction && !strcmp( pszAction, "attack" ) )
		iButton = IN_ATTACK;
	else if ( pszAction && !strcmp( pszAction, "attack2" ) )
		iButton = IN_ATTACK2;
	else
	{
		RcDbgTrace( "[rcenh_test] dual_action unknown='%s'\n", pszAction ? pszAction : "(none)" );
		return;
	}

	pPlayer->pev->button = iButton;
	pPlayer->m_afButtonPressed |= iButton;
	pDual->ItemPostFrame();
	pPlayer->m_afButtonPressed &= ~iButton;
	pPlayer->pev->button = 0;

	CDualWeapon *pWeapon = GetClassPtr( (CDualWeapon *)pDual->pev );
	RcDbgTrace( "[rcenh_test] dual_action action='%s' ids=%d,%d hand=%d/%d nextPrimary=%.2f nextSecondary=%.2f\n",
		pszAction, pWeapon->m_iLeftWeaponID, pWeapon->m_iRightWeaponID,
		pPlayer->m_iDualWeaponLeftAmmo, pPlayer->m_iDualWeaponRightAmmo,
		pWeapon->m_flNextPrimaryAttack, pWeapon->m_flNextSecondaryAttack );
}

static void RcnhTestDualReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pDual = RcnhTestFindWeapon( pPlayer, "weapon_dualweapon" );
	if ( !pPlayer || !pDual )
	{
		RcDbgTrace( "[rcenh_test] dual_report missing dual\n" );
		return;
	}

	CDualWeapon *pWeapon = GetClassPtr( (CDualWeapon *)pDual->pev );
	CBasePlayerWeapon *pLeft = pPlayer->GetPlayerWeapon( pWeapon->m_iLeftWeaponID );
	CBasePlayerWeapon *pRight = pPlayer->GetPlayerWeapon( pWeapon->m_iRightWeaponID );
	const int iGlock = CBasePlayer::GetAmmoIndex( "glock" );
	const int iP345 = CBasePlayer::GetAmmoIndex( "p345" );
	const int iVP70 = CBasePlayer::GetAmmoIndex( "vp70" );

	RcDbgTrace( "[rcenh_test] dual_report active='%s' ids=%d,%d hand=%d/%d clip=%d/%d reserve=%d,%d,%d hidden=%d,%d,%d\n",
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)",
		pWeapon->m_iLeftWeaponID, pWeapon->m_iRightWeaponID,
		pPlayer->m_iDualWeaponLeftAmmo, pPlayer->m_iDualWeaponRightAmmo,
		pLeft ? pLeft->m_iClip : -1, pRight ? pRight->m_iClip : -1,
		iGlock >= 0 ? pPlayer->m_rgAmmo[iGlock] : -1,
		iP345 >= 0 ? pPlayer->m_rgAmmo[iP345] : -1,
		iVP70 >= 0 ? pPlayer->m_rgAmmo[iVP70] : -1,
		iGlock >= 0 ? pPlayer->rcExtraAmmo[iGlock] : -1,
		iP345 >= 0 ? pPlayer->rcExtraAmmo[iP345] : -1,
		iVP70 >= 0 ? pPlayer->rcExtraAmmo[iVP70] : -1 );
	RcnhTestHiddenReport_f();
}

static void RcnhTestDualSwitch_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBasePlayerWeapon *pDual = RcnhTestFindWeapon( pPlayer, "weapon_dualweapon" );
	if ( !pPlayer || !pDual )
		return;

	CDualWeapon *pWeapon = GetClassPtr( (CDualWeapon *)pDual->pev );
	const char *pszWhich = g_engfuncs.pfnCmd_Argv( 1 );
	CBasePlayerWeapon *pTarget = NULL;

	if ( pszWhich && !strcmp( pszWhich, "left" ) )
		pTarget = pPlayer->GetPlayerWeapon( pWeapon->m_iLeftWeaponID );
	else if ( pszWhich && !strcmp( pszWhich, "right" ) )
		pTarget = pPlayer->GetPlayerWeapon( pWeapon->m_iRightWeaponID );
	else
		pTarget = pDual;

	if ( pTarget )
		pPlayer->SwitchWeapon( pTarget );
	RcDbgTrace( "[rcenh_test] dual_switch target='%s' current='%s'\n",
		pTarget ? STRING( pTarget->pev->classname ) : "(none)",
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)" );
}

static CBaseEntity *s_pRcnhDropped = NULL;

static int RcnhTestSlotForClass( CBasePlayer *pPlayer, const char *pszClass )
{
	if ( !pPlayer || !pszClass )
		return 0;

	for ( int i = 1; i <= pPlayer->RcInventoryActiveSlots(); i++ )
	{
		if ( pPlayer->IsSlotFree( pPlayer->RcInventorySlot( i ) ) )
			continue;

		const char *psz = pPlayer->GetDescriptionFromItem( "classname", (char *)STRING( pPlayer->RcInventorySlot( i ) ) );
		if ( psz && !strcmp( psz, pszClass ) )
			return i;
	}
	return 0;
}

static void RcnhTestInventoryReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	int iOccupied = 0;
	for ( int i = 1; i <= pPlayer->RcInventoryActiveSlots(); i++ )
	{
		if ( !pPlayer->IsSlotFree( pPlayer->RcInventorySlot( i ) ) )
			iOccupied++;
	}

	const int iGlock = CBasePlayer::GetAmmoIndex( "glock" );
	const int iP345 = CBasePlayer::GetAmmoIndex( "p345" );
	const int iSyringe = CBasePlayer::GetAmmoIndex( "syringe" );
	const int iFlare = CBasePlayer::GetAmmoIndex( "flares" );
	CBasePlayerWeapon *pGlock = RcnhTestFindWeapon( pPlayer, "weapon_glock" );

	RcDbgTrace( "[rcenh_test] inventory_report occupied=%d/%d glockCount=%d glockClip=%d glockReserve=%d glockHidden=%d p345Reserve=%d syringe=%d/%d syringeDisplay=%d flare=%d/%d active='%s'\n",
		iOccupied, pPlayer->RcInventoryActiveSlots(),
		pPlayer->RcInventoryClassCount( "weapon_glock" ), pGlock ? pGlock->m_iClip : -1,
		iGlock >= 0 ? pPlayer->m_rgAmmo[iGlock] : -1, iGlock >= 0 ? pPlayer->rcExtraAmmo[iGlock] : -1,
		iP345 >= 0 ? pPlayer->m_rgAmmo[iP345] : -1,
		iSyringe >= 0 ? pPlayer->m_rgAmmo[iSyringe] : -1, iSyringe >= 0 ? pPlayer->rcExtraAmmo[iSyringe] : -1,
		iSyringe >= 0 ? pPlayer->RcAmmoDisplayAmount( iSyringe, -1 ) : -1,
		iFlare >= 0 ? pPlayer->m_rgAmmo[iFlare] : -1, iFlare >= 0 ? pPlayer->rcExtraAmmo[iFlare] : -1,
		pPlayer->m_pActiveItem ? STRING( pPlayer->m_pActiveItem->pev->classname ) : "(none)" );
}

static void RcnhTestDrop_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	const char *pszClass = g_engfuncs.pfnCmd_Argv( 1 );
	if ( !pPlayer || !pszClass || !*pszClass )
		return;

	CBasePlayerWeapon *pWeapon = RcnhTestFindWeapon( pPlayer, pszClass );
	if ( !pWeapon )
	{
		RcDbgTrace( "[rcenh_test] drop missing class='%s'\n", pszClass );
		return;
	}

	s_pRcnhDropped = pWeapon;
	const int iSlot = RcnhTestSlotForClass( pPlayer, pszClass );
	RcDbgTrace( "[rcenh_test] drop before class='%s' item=%p slot=%d\n", pszClass, pWeapon, iSlot );
	pPlayer->DropPlayerItem( (char *)pszClass, iSlot );
	if ( pWeapon->m_pPlayer == pPlayer )
	{
		// Consumables keep their carried weapon and create a separate world
		// pickup. Select the new pickup nearest the dropping player.
		CBaseEntity *pBest = NULL;
		float flBest = 1.0e9f;
		for ( CBaseEntity *pEntity = UTIL_FindEntityByClassname( NULL, pszClass ); pEntity;
			pEntity = UTIL_FindEntityByClassname( pEntity, pszClass ) )
		{
			if ( pEntity == pWeapon || pEntity->pev->armorvalue != 666 )
				continue;
			const float flDistance = ( pEntity->pev->origin - pPlayer->pev->origin ).Length();
			if ( flDistance < flBest )
			{
				pBest = pEntity;
				flBest = flDistance;
			}
		}
		if ( pBest )
			s_pRcnhDropped = pBest;
	}
	RcDbgTrace( "[rcenh_test] drop after class='%s' item=%p points=%d\n", pszClass, s_pRcnhDropped,
		s_pRcnhDropped ? s_pRcnhDropped->pev != NULL : 0 );
	RcnhTestInventoryReport_f();
}

static void RcnhTestPickupDropped_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer || !s_pRcnhDropped )
	{
		RcDbgTrace( "[rcenh_test] pickup_dropped missing player=%d item=%p\n", pPlayer != NULL, s_pRcnhDropped );
		return;
	}

	CBasePlayerItem *pItem = (CBasePlayerItem *)s_pRcnhDropped;
	RcDbgTrace( "[rcenh_test] pickup_dropped before item=%p class='%s'\n", pItem, STRING( pItem->pev->classname ) );
	pPlayer->pev->button |= IN_USE;
	pPlayer->m_afButtonPressed |= IN_USE;
	pItem->DefaultTouch( pPlayer );
	pPlayer->pev->button &= ~IN_USE;
	pPlayer->m_afButtonPressed &= ~IN_USE;
	RcDbgTrace( "[rcenh_test] pickup_dropped after item=%p removed=%d\n", s_pRcnhDropped,
		s_pRcnhDropped->pev == NULL || s_pRcnhDropped->pev->solid == SOLID_NOT );
	s_pRcnhDropped = NULL;
	RcnhTestInventoryReport_f();
}

static void RcnhTestSyringeSetup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	const int iVisible = atoi( g_engfuncs.pfnCmd_Argv( 1 ) );
	const int iHidden = atoi( g_engfuncs.pfnCmd_Argv( 2 ) );
	const int iAmmo = CBasePlayer::GetAmmoIndex( "syringe" );
	if ( !pPlayer || iAmmo < 0 || iAmmo >= MAX_AMMO_SLOTS || iVisible < 0 || iHidden < 0 )
		return;

	// Remove prior dropped world syringes so matrix cases cannot reuse them.
	for ( CBaseEntity *pEntity = UTIL_FindEntityByClassname( NULL, "weapon_syringe" ); pEntity; )
	{
		CBaseEntity *pNext = UTIL_FindEntityByClassname( pEntity, "weapon_syringe" );
		if ( pEntity->pev->armorvalue == 666 && ( (CBasePlayerItem *)pEntity )->m_pPlayer == NULL )
			UTIL_Remove( pEntity );
		pEntity = pNext;
	}
	s_pRcnhDropped = NULL;

	// Remove all carried syringe instances and their inventory slots.
	for ( int iGuard = 0; iGuard < 8; iGuard++ )
	{
		CBasePlayerWeapon *pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_syringe" );
		if ( !pWeapon )
			break;
		const int iSlot = RcnhTestSlotForClass( pPlayer, "weapon_syringe" );
		if ( iSlot )
			pPlayer->ClearOutSlot( iSlot, 0 );
		pWeapon->DestroyItem();
	}

	CBasePlayerWeapon *pWeapon = NULL;
	if ( iVisible + iHidden > 0 )
	{
		pPlayer->GiveNamedItem( "weapon_syringe", false, true );
		pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_syringe" );
		if ( pWeapon )
		{
			pPlayer->SwitchWeapon( pWeapon );
			pWeapon->old_m_iAmmo = -1;
		}
	}

	pPlayer->m_rgAmmo[iAmmo] = iVisible;
	pPlayer->rcExtraAmmo[iAmmo] = iHidden;
	pPlayer->TabulateAmmo();
	RcDbgTrace( "[rcenh_test] syringe_setup visible=%d hidden=%d total=%d weapon=%d\n",
		iVisible, iHidden, iVisible + iHidden, pWeapon != NULL );
}

static void RcnhTestPickupSyringeOne_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	CBasePlayerItem *pItem = NULL;
	for ( CBaseEntity *pEntity = UTIL_FindEntityByClassname( NULL, "weapon_syringe" ); pEntity;
		pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_syringe" ) )
	{
		CBasePlayerItem *pCandidate = (CBasePlayerItem *)pEntity;
		if ( pCandidate->m_pPlayer == NULL && pEntity->pev->armorvalue == 666 )
		{
			pItem = pCandidate;
			break;
		}
	}

	if ( !pItem )
	{
		RcDbgTrace( "[rcenh_test] pickup_syringe_one no dropped pickup\n" );
		RcnhTestInventoryReport_f();
		return;
	}

	RcDbgTrace( "[rcenh_test] pickup_syringe_one before item=%p\n", pItem );
	pPlayer->pev->button |= IN_USE;
	pPlayer->m_afButtonPressed |= IN_USE;
	pItem->DefaultTouch( pPlayer );
	pPlayer->pev->button &= ~IN_USE;
	pPlayer->m_afButtonPressed &= ~IN_USE;
	RcnhTestInventoryReport_f();
}

static void RcnhTestUseOnce_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	pPlayer->pev->v_angle.x = 89.0f;
	pPlayer->pev->v_angle.y = 0.0f;
	pPlayer->pev->v_angle.z = 0.0f;
	pPlayer->pev->button |= IN_USE;
	pPlayer->m_afButtonPressed |= IN_USE;
	pPlayer->PlayerUse();
	pPlayer->pev->button &= ~IN_USE;
	pPlayer->m_afButtonPressed &= ~IN_USE;
	RcDbgTrace( "[rcenh_test] use_once complete\n" );
}

static void RcnhTestMapAmmoGlock_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iAmmo = CBasePlayer::GetAmmoIndex( "glock" );
	if ( iAmmo < 0 || iAmmo >= MAX_AMMO_SLOTS )
		return;

	// Put the visible reserve at its single-player carry cap, then exercise every real
	// ammo_glock entity in the loaded map through its own CGlockAmmo::AddAmmo.
	pPlayer->m_rgAmmo[iAmmo] = 150;
	const int iBefore = pPlayer->rcExtraAmmo[iAmmo];
	int iBoxes = 0;
	int iAccepted = 0;

	for ( CBaseEntity *pEntity = UTIL_FindEntityByClassname( NULL, "ammo_glock" );
		pEntity;
		pEntity = UTIL_FindEntityByClassname( pEntity, "ammo_glock" ) )
	{
		iBoxes++;
		if ( ( (CBasePlayerAmmo *)pEntity )->AddAmmo( pPlayer ) )
			iAccepted++;
	}

	RcDbgTrace( "[rcenh_test] map_ammo_glock map='%s' boxes=%d accepted=%d extraBefore=%d extraAfter=%d reserve=%d\n",
		STRING( gpGlobals->mapname ), iBoxes, iAccepted, iBefore, pPlayer->rcExtraAmmo[iAmmo],
		pPlayer->m_rgAmmo[iAmmo] );
}

static void RcnhTestComputer_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	CBaseEntity *pComputer = UTIL_FindEntityByClassname( NULL, "cof_computer" );
	if ( !pComputer )
	{
		RcDbgTrace( "[rcenh_test] computer missing class=cof_computer\n" );
		return;
	}

	pComputer->Use( pPlayer, pPlayer, USE_ON, 0 );
	RcDbgTrace( "[rcenh_test] computer_use class=cof_computer target='%s' map='%s'\n",
		pComputer->pev->targetname ? STRING( pComputer->pev->targetname ) : "",
		STRING( gpGlobals->mapname ) );
}

static void RcnhTestUserDoc_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	CBaseEntity *pNote = UTIL_FindEntityByClassname( NULL, "cof_passwordnote" );
	if ( !pNote )
	{
		RcDbgTrace( "[rcenh_test] userdoc missing class=cof_passwordnote\n" );
		return;
	}

	pNote->Use( pPlayer, pPlayer, USE_ON, 0 );
	RcDbgTrace( "[rcenh_test] userdoc_use class=cof_passwordnote map='%s'\n",
		STRING( gpGlobals->mapname ) );
}

static void RcnhTestClothes_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	CBaseEntity *pMenu = UTIL_FindEntityByClassname( NULL, "cof_clothesmenu" );
	if ( !pMenu )
	{
		RcDbgTrace( "[rcenh_test] clothes missing class=cof_clothesmenu\n" );
		return;
	}

	pMenu->Use( pPlayer, pPlayer, USE_ON, 0 );
	RcDbgTrace( "[rcenh_test] clothes_use class=cof_clothesmenu map='%s'\n",
		STRING( gpGlobals->mapname ) );
}

static void RcnhTestHiddenReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const int iGlock = CBasePlayer::GetAmmoIndex( "glock" );
	const int iSyringe = CBasePlayer::GetAmmoIndex( "syringe" );
	const int iFlare = CBasePlayer::GetAmmoIndex( "flares" );

	RcDbgTrace( "[rcenh_test] hidden_display glock=%d/%d->%d syringe=%d/%d->%d flare=%d/%d->%d\n",
		iGlock >= 0 ? pPlayer->m_rgAmmo[iGlock] : -1, iGlock >= 0 ? pPlayer->rcExtraAmmo[iGlock] : -1,
		iGlock >= 0 ? pPlayer->RcAmmoDisplayAmount( iGlock ) : -1,
		iSyringe >= 0 ? pPlayer->m_rgAmmo[iSyringe] : -1, iSyringe >= 0 ? pPlayer->rcExtraAmmo[iSyringe] : -1,
		iSyringe >= 0 ? pPlayer->RcAmmoDisplayAmount( iSyringe ) : -1,
		iFlare >= 0 ? pPlayer->m_rgAmmo[iFlare] : -1, iFlare >= 0 ? pPlayer->rcExtraAmmo[iFlare] : -1,
		iFlare >= 0 ? pPlayer->RcAmmoDisplayAmount( iFlare ) : -1 );
}

static void RcnhTestHiddenDisplaySetup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
		return;

	const char *pszWhich = g_engfuncs.pfnCmd_Argv( 1 );
	if ( !pszWhich || !*pszWhich )
		pszWhich = "glock";

	const char *s_Classes[] = { "weapon_glock", "weapon_syringe", "weapon_flare", NULL };
	for ( int i = 0; s_Classes[i]; i++ )
	{
		if ( !RcnhTestFindWeapon( pPlayer, s_Classes[i] ) )
			pPlayer->GiveNamedItem( s_Classes[i], false, true );
	}

	const int iGlock = CBasePlayer::GetAmmoIndex( "glock" );
	const int iSyringe = CBasePlayer::GetAmmoIndex( "syringe" );
	const int iFlare = CBasePlayer::GetAmmoIndex( "flares" );

	if ( iGlock >= 0 )
	{
		pPlayer->m_rgAmmo[iGlock] = 150;
		pPlayer->rcExtraAmmo[iGlock] = 2;
		pPlayer->m_rgAmmoLast[iGlock] = -1;
	}
	if ( iSyringe >= 0 )
	{
		pPlayer->m_rgAmmo[iSyringe] = 10;
		pPlayer->rcExtraAmmo[iSyringe] = 2;
		pPlayer->m_rgAmmoLast[iSyringe] = -1;
	}
	if ( iFlare >= 0 )
	{
		pPlayer->m_rgAmmo[iFlare] = 5;
		pPlayer->rcExtraAmmo[iFlare] = 1;
		pPlayer->m_rgAmmoLast[iFlare] = -1;
	}

	// Invalidate per-weapon reserve caches so the next UpdateClientData sends
	// the display-only totals through the normal WpnInfo path.
	for ( int i = 0; i < MAX_ITEM_TYPES; i++ )
	{
		for ( CBasePlayerItem *pItem = pPlayer->m_rgpPlayerItems[i]; pItem; pItem = pItem->m_pNext )
		{
			if ( pItem->pszAmmo1() )
				( (CBasePlayerWeapon *)pItem )->old_m_iAmmo = -1;
		}
	}

	CBasePlayerWeapon *pWeapon = NULL;
	if ( !strcmp( pszWhich, "syringe" ) )
		pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_syringe" );
	else if ( !strcmp( pszWhich, "flare" ) )
		pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_flare" );
	else
		pWeapon = RcnhTestFindWeapon( pPlayer, "weapon_glock" );

	if ( pWeapon )
		pPlayer->SwitchWeapon( pWeapon );

	RcnhTestHiddenReport_f();
}

static void RcnhTestGive_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
	{
		RcDbgTrace( "[rcenh_test] give no player\n" );
		return;
	}

	const char *pszClass = g_engfuncs.pfnCmd_Argv( 1 );
	if ( !pszClass || !*pszClass )
	{
		RcDbgTrace( "[rcenh_test] give usage: rcnh_test_give <weapon_*|ammo_*|item_*> [count]\n" );
		return;
	}

	if ( strncmp( pszClass, "weapon_", 7 ) && strncmp( pszClass, "ammo_", 5 ) && strncmp( pszClass, "item_", 5 ) )
	{
		RcDbgTrace( "[rcenh_test] give refused class='%s' (weapon_/ammo_/item_ only)\n", pszClass );
		return;
	}

	int iCount = 1;
	if ( g_engfuncs.pfnCmd_Argc() >= 3 )
		iCount = atoi( g_engfuncs.pfnCmd_Argv( 2 ) );
	if ( iCount < 1 )
		iCount = 1;
	if ( iCount > 20 )
		iCount = 20;

	for ( int i = 0; i < iCount; i++ )
		pPlayer->GiveNamedItem( pszClass, false, true );

	RcDbgTrace( "[rcenh_test] give class='%s' count=%d\n", pszClass, iCount );
}

static void RcnhTestDoctorSetup_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	if ( !pPlayer )
	{
		RcDbgTrace( "[rcenh_test] doctor no player\n" );
		return;
	}

	Vector vecPos( -500.0f, 420.0f, 324.0f );
	if ( g_engfuncs.pfnCmd_Argc() >= 4 )
	{
		vecPos.x = (float)atof( g_engfuncs.pfnCmd_Argv( 1 ) );
		vecPos.y = (float)atof( g_engfuncs.pfnCmd_Argv( 2 ) );
		vecPos.z = (float)atof( g_engfuncs.pfnCmd_Argv( 3 ) );
	}

	int iGun = 1;
	if ( g_engfuncs.pfnCmd_Argc() >= 5 )
		iGun = atoi( g_engfuncs.pfnCmd_Argv( 4 ) );
	if ( iGun != 2 )
		iGun = 1;

	pPlayer->pev->health = 100.0f;
	pPlayer->m_iDoctorWeapon = iGun;
	UTIL_SetOrigin( pPlayer, vecPos );
	pPlayer->pev->velocity = g_vecZero;

	CBaseEntity *pBoss = UTIL_FindEntityByClassname( NULL, "monster_doctorboss" );
	RcDbgTrace( "[rcenh_test] doctor_setup boss=%d gun=%d hp=%.1f origin=%.1f %.1f %.1f\n",
		pBoss != NULL, iGun, pPlayer->pev->health,
		pPlayer->pev->origin.x, pPlayer->pev->origin.y, pPlayer->pev->origin.z );
}

static void RcnhTestDoctorReport_f( void )
{
	CBasePlayer *pPlayer = RcnhTestPlayer();
	CBaseEntity *pBoss = UTIL_FindEntityByClassname( NULL, "monster_doctorboss" );

	RcDbgTrace( "[rcenh_test] doctor_report player=%d hp=%.1f origin=%.1f %.1f %.1f boss=%d bossHealth=%.1f\n",
		pPlayer != NULL, pPlayer ? pPlayer->pev->health : -1.0f,
		pPlayer ? pPlayer->pev->origin.x : 0.0f, pPlayer ? pPlayer->pev->origin.y : 0.0f, pPlayer ? pPlayer->pev->origin.z : 0.0f,
		pBoss != NULL, pBoss ? pBoss->pev->health : -1.0f );
}

void RcnhRegisterServerTests( void )
{
	g_engfuncs.pfnAddServerCommand( "rcnh_test_hidden_pickup", RcnhTestHiddenPickup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_ammo_only", RcnhTestAmmoOnly_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_slots", RcnhTestSlots_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_pull_hidden", RcnhTestPullHidden_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_fill_inventory", RcnhTestFillInventory_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_code_note", RcnhTestCodeNote_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_legacy_duplicate", RcnhTestLegacyDuplicate_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_legacy_collapse", RcnhTestLegacyCollapse_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_show_glock_0", RcnhTestShowGlock0_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_show_glock_1", RcnhTestShowGlock1_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_glock_setup", RcnhTestGlockSetup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_glock_report", RcnhTestGlockReport_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_shotgun_setup", RcnhTestShotgunSetup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_shotgun_report", RcnhTestShotgunReport_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_tape_save_ui", RcnhTestTapeSaveUi_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_tape_load_ui", RcnhTestTapeLoadUi_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_save_state_report", RcnhTestSaveStateReport_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_dualwield_glocks", RcnhTestDualWieldGlocks_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_dual_setup", RcnhTestDualSetup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_dual_set", RcnhTestDualSet_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_dual_action", RcnhTestDualAction_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_dual_report", RcnhTestDualReport_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_dual_switch", RcnhTestDualSwitch_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_inventory_report", RcnhTestInventoryReport_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_drop", RcnhTestDrop_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_pickup_dropped", RcnhTestPickupDropped_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_syringe_setup", RcnhTestSyringeSetup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_pickup_syringe_one", RcnhTestPickupSyringeOne_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_use_once", RcnhTestUseOnce_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_map_ammo_glock", RcnhTestMapAmmoGlock_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_computer", RcnhTestComputer_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_userdoc", RcnhTestUserDoc_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_clothes", RcnhTestClothes_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_hidden_display_setup", RcnhTestHiddenDisplaySetup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_hidden_display_report", RcnhTestHiddenReport_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_give", RcnhTestGive_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_doctor", RcnhTestDoctorSetup_f );
	g_engfuncs.pfnAddServerCommand( "rcnh_test_doctor_report", RcnhTestDoctorReport_f );
}

#endif
