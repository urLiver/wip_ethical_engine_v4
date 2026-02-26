#include "game.hpp"

#include <cell\pad.h>

#include "..\menu\menu.hpp"

#include <fastmath.h>

/*
	Important:
	
	functions and detours dont follow standart naming to make them standout against there normal functions in symbol.hpp and also to make it easier to find out which is which for the hook placing
*/

float spinning_stuff_angle = 0;
bool double_next_nade = false;

namespace game 
{
	detour* detour_Weapon_Throw_Grenade;
	gentity_s* hook_Weapon_Throw_Grenade(
		gentity_s *ent, 
		weaponParms *wp
	) {
		gentity_s* ret = detour_Weapon_Throw_Grenade->invoke< gentity_s* >( ent, wp );

		if( ! double_next_nade && ent == GetEntity( CG_GetClientNumForLocal( LOCAL_CLIENT_0 ) ) && menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kDoubleThrownGrenades ) )
		{
			double_next_nade = true;
			Weapon_Throw_Grenade( ent, wp );
			double_next_nade = false;
		}

		return ret;
	}

	detour* detour_CL_InitCGame;
	void hook_CL_InitCGame(
		LocalClientNum_t localClientNum 
	) {
		detour_CL_InitCGame->invoke( localClientNum );
		
		menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kFireGrenades )->ClearArrayAndValue();
		menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kFireGrenades )->AddArrayElement( "None" );
		menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kFireGrenades )->UpdateDisplayText();
		
		menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kGiveWeapon )->ClearArrayAndValue();
		menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kGiveWeapon )->AddArrayElement( "None" );
		menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kGiveWeapon )->UpdateDisplayText();

		for ( int weapon_idx = 0; weapon_idx < game::BG_GetNumWeapons(); weapon_idx++ )
		{
			WeaponCompleteDef* weapon_complete_definition = bg_weaponCompleteDefs[ weapon_idx ];
			
			if( weapon_complete_definition != NULL )
			{	
				switch ( weapon_complete_definition->weapDef->weapClass )
				{
					case WEAPCLASS_RIFLE:
					case WEAPCLASS_SNIPER:
					case WEAPCLASS_MG:
					case WEAPCLASS_SMG:
					case WEAPCLASS_SPREAD:
					case WEAPCLASS_PISTOL:
					case WEAPCLASS_GRENADE:
						menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kGiveWeapon )->AddArrayElement( std::string( weapon_complete_definition->szInternalName ) );
						break;

					case WEAPCLASS_ROCKETLAUNCHER:
						menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kFireGrenades )->AddArrayElement( std::string( weapon_complete_definition->szInternalName ) );
						menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kGiveWeapon )->AddArrayElement( std::string( weapon_complete_definition->szInternalName ) );
						break;

					case WEAPCLASS_NON_PLAYER:
						menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kFireGrenades )->AddArrayElement( std::string( weapon_complete_definition->szInternalName ) );
						break;
				}
			}
		}
	}
	
	detour* detour_Bullet_Fire;
	int hook_Bullet_Fire( 
		gentity_s *attacker, 
		double spread, 
		weaponParms *wp, 
		gentity_s *weaponEnt, 
		int gameTime, 
		bool noRicochet 
	) {
        int ret = detour_Bullet_Fire->invoke< int >( attacker, spread, wp, weaponEnt, gameTime, noRicochet );

		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kFireGrenades ) != 0 && attacker == GetEntity( CG_GetClientNumForLocal( LOCAL_CLIENT_0 ) ) )
		{
			Weapon weapon;
			G_GetWeaponForName( &weapon, menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kFireGrenades )->GetCurrentValueString().c_str() );

			wp->weapon = weapon;
			wp->isAlternate = false;

			Weapon_GrenadeLauncher_Fire( attacker, weapon, wp );
		}
	
		return ret;
	}

	detour* detour_BG_GetWeaponFireType;
	weapFireType_t hook_BG_GetWeaponFireType( 
		Weapon *weapon, 
		Weapon *isAlternate 
	) {
		weapFireType_t ret = detour_BG_GetWeaponFireType->invoke< weapFireType_t >( weapon, isAlternate );

		switch ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kWeaponFireType ) )
		{
			case 1:
				return WEAPON_FIRETYPE_SINGLESHOT;
				break;
			case 2:
				return WEAPON_FIRETYPE_BURSTFIRE2;
				break;
			case 3:
				return WEAPON_FIRETYPE_BURSTFIRE3;
				break;
			case 4:
				return WEAPON_FIRETYPE_BURSTFIRE4;
				break;
			case 5:
				return WEAPON_FIRETYPE_FULLAUTO;
				break;
			default:
				return ret;
				break;
		}
	}

	detour* detour_BG_GetDamage;
	int hook_BG_GetDamage( 
		Weapon *weapon, 
		Weapon *isAlternate 
	) {
		int ret = detour_BG_GetDamage->invoke< int >( weapon, isAlternate );
		
		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kInfiniteDamage ) )
		{
			return 99999;
		}

		return ret;
	}

	detour* detour_BG_GetSpreadForWeapon;
	void hook_BG_GetSpreadForWeapon( 
		playerState_s *ps, 
		Weapon *weapon, 
		float *minSpread, 
		float *maxSpread 
	) {
		detour_BG_GetSpreadForWeapon->invoke( ps, weapon, minSpread, maxSpread );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoSpread ) && IsPsFromLocalClient( ps ) )
		{
			*minSpread = 0.0f;
			*maxSpread = 0.0f;
		}
	}

	detour* detour_CG_DrawPlayerWeaponAmmoClipGraphic;
	void hook_CG_DrawPlayerWeaponAmmoClipGraphic( 
		LocalClientNum_t localClientNum, 
		rectDef_s *rect, 
		const float *color, 
		PlayerHandIndex hand 
	) {
		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kBottomlessClip ) && localClientNum == LOCAL_CLIENT_0 )
		{
			return;
		}

		detour_CG_DrawPlayerWeaponAmmoClipGraphic->invoke( localClientNum, rect, color, hand );
	}

	detour* detour_BG_GetClipSize;
	int hook_BG_GetClipSize( 
		playerState_s *ps, 
		Weapon *weapon, 
		bool isAlternate 
	) {
		int ret = detour_BG_GetClipSize->invoke< int >( ps, weapon, isAlternate );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kBottomlessClip ) && IsPsFromLocalClient( ps ) )
		{
			return 9999;
		}

		return ret;
	}

	detour* detour_BG_ReloadEmptyTime;
	int hook_BG_ReloadEmptyTime( 
		Weapon *weapon, 
		bool isAlternate, 
		bool isDualWielding 
	) {
		int ret = detour_BG_ReloadEmptyTime->invoke< int >( weapon, isAlternate, isDualWielding );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kInstantReload ) )
		{
			return 1;
		}

		return ret;
	}

	detour* detour_BG_ReloadTime;
	int hook_BG_ReloadTime( 
		Weapon *weapon, 
		bool isAlternate, 
		bool isDualWielding 
	) {
		int ret = detour_BG_ReloadTime->invoke< int >( weapon, isAlternate, isDualWielding );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kInstantReload ) )
		{
			return 1;
		}

		return ret;
	}

	detour* detour_BG_ReloadAddTime;
	int hook_BG_ReloadAddTime( 
		Weapon *weapon, 
		bool isAlternate, 
		bool isDualWielding 
	) {
		int ret = detour_BG_ReloadAddTime->invoke< int >( weapon, isAlternate, isDualWielding );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kInstantReload ) )
		{				
			return 1;
		}

		return ret;
	}

	detour* detour_BG_GetFireTime;
	void hook_BG_GetFireTime( 
		Weapon *weapon, 
		bool isAlternate, 
		bool isDualWielding, 
		int *fireTime, 
		int *fireDelay
	) {
		detour_BG_GetFireTime->invoke( weapon, isAlternate, isDualWielding, fireTime, fireDelay );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoShootingCooldown ) )
		{
			*fireTime = 1;
		}
	}

	detour* detour_BG_IsArmorPiercing;
	bool hook_BG_IsArmorPiercing( 
		Weapon *weapon, 
		Weapon *isAlternate 
	) {
		return menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kAlwaysArmorPiercing ) ? true : detour_BG_IsArmorPiercing->invoke< bool >( weapon, isAlternate );
	}

	detour* detour_BG_WeaponBlocksProne;
	int hook_BG_WeaponBlocksProne( 
		Weapon *weapon, 
		Weapon *isAlternate 
	) {
		return menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kUnblockBlockedProne ) ? false : detour_BG_WeaponBlocksProne->invoke< int >( weapon, isAlternate );
	}

	detour* detour_BG_IsBoltAction;
	bool hook_BG_IsBoltAction( 
		Weapon *weapon, 
		Weapon *isAlternate 
	) {
		return menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kOnlyBoltAction ) ? true : detour_BG_IsBoltAction->invoke< bool >( weapon, isAlternate );
	}

	detour* detour_BG_CalculateWeaponMovement;
	void hook_BG_CalculateWeaponMovement( 
		weaponState_t *ws, 
		float *origin, 
		float *angles 
	) {
		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoBob ) && IsPsFromLocalClient( ws->ps ) )
		{
			ws->xyspeed = 0.0f;
		}

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoSway ) && IsPsFromLocalClient( ws->ps ) )
		{
			angles = nullptr;
		}
	
		detour_BG_CalculateWeaponMovement->invoke( ws, origin, angles );
	}

	detour* detour_BG_WeaponIsDualWield;
	bool hook_BG_WeaponIsDualWield( 
		Weapon* weapon 
	) {
		static libpsutil::symbol< weapClass_t ( Weapon *weapon, bool isAlternate ) > BG_GetWeaponClass{ 0x2BD968 };

		bool ret = detour_BG_WeaponIsDualWield->invoke<bool>( weapon );

		weapClass_t weaponClass = BG_GetWeaponClass( weapon, 0 );

		if ( weaponClass != WEAPCLASS_PISTOL )
		{
			return ret;
		}

		return menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kAkimboPistols ) ? true : ret;
	}

	detour* detour_BG_CalculateViewMovement_VerticalBobFactor;
	float hook_BG_CalculateViewMovement_VerticalBobFactor( 
		playerState_s *ps, 
		double cycle, 
		double speed 
	) {
		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoBob ) && IsPsFromLocalClient( ps ) )
		{
			return 0.0f;
		}

		return detour_BG_CalculateViewMovement_VerticalBobFactor->invoke< float >( ps, cycle, speed );
	}

	detour* detour_BG_CalculateViewMovement_HorizontalBobFactor;
	float hook_BG_CalculateViewMovement_HorizontalBobFactor( 
		playerState_s *ps,
		double cycle, 
		double speed 
	) {
		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoBob ) && IsPsFromLocalClient( ps ) )
		{
			return 0.0f;
		}

		return detour_BG_CalculateViewMovement_HorizontalBobFactor->invoke< float >( ps, cycle, speed );
	}

	detour* detour_CG_FireWeapon;
	void hook_CG_FireWeapon( 
		LocalClientNum_t localClientNum, 
		centity_s *cent, 
		int event, 
		int knownHitClientNum, 
		const unsigned __int16 tagName, 
		Weapon *iweapon, 
		bool isAlternate, 
		bool isPlayerView 
	) {
		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoRecoil ) && localClientNum == LOCAL_CLIENT_0 )
		{
			isPlayerView = false;
		}

		detour_CG_FireWeapon->invoke( localClientNum, cent, event, knownHitClientNum, tagName, iweapon, isAlternate, isPlayerView );
	}

	detour* detour_sys_io_cellPadGetData;
	int hook_sys_io_cellPadGetData( 
		unsigned int port, 
		CellPadData* data ) 
	{
		if ( port != 0 )
		{	
			return detour_sys_io_cellPadGetData->invoke< int >( port, data );
		}

		CellPadData PadData = CellPadData();

		int ret = cellPadGetData( port, &PadData );
		std::memcpy( data, &PadData, sizeof( CellPadData ) );

		menu::menu_ui.UpdateButtons( ( ( PadData.button[ 3 ] << 8 ) + PadData.button[ 2 ] ) );

		if( menu::menu_ui.IsOpen() )
		{
			data->button[ CELL_PAD_BTN_OFFSET_DIGITAL1 ] &= ~( CELL_PAD_CTRL_LEFT | CELL_PAD_CTRL_DOWN | CELL_PAD_CTRL_RIGHT | CELL_PAD_CTRL_UP );
			data->button[ CELL_PAD_BTN_OFFSET_DIGITAL2 ] &= ~( CELL_PAD_CTRL_CROSS | CELL_PAD_CTRL_CIRCLE | CELL_PAD_CTRL_R1 | CELL_PAD_CTRL_L1 );
		}

		return ret;
	}

	detour* detour_Menu_PaintAll_Internal;
	void hook_Menu_PaintAll_Internal( 
		UiContext* Uc, 
		int init 
	) {
		if ( init == 0 && ! CL_IsLocalClientInGame( LOCAL_CLIENT_0 ) )
		{
			return detour_Menu_PaintAll_Internal->invoke( Uc, init );
		}
		else if( init == 1 && CL_IsLocalClientInGame( LOCAL_CLIENT_0 ) )
		{
			return detour_Menu_PaintAll_Internal->invoke( Uc, init );
		}
		else if ( Uc->localClientNum != 0 )
		{
			return detour_Menu_PaintAll_Internal->invoke( Uc, init );
		}

		menu::RenderVisuals();

		detour_Menu_PaintAll_Internal->invoke( Uc, init );

		menu::DoubleAnimationsAnimate();

		menu::menu_ui.HandleInput();

		menu::menu_ui.RenderUi();

		if ( ++spinning_stuff_angle > 360 )
		{
			spinning_stuff_angle = 0;
		}
	}

	detour* detour_UI_AssetCache;
	int hook_UI_AssetCache(
		void
	) {
		menu::LoadAssets();
		
		return detour_UI_AssetCache->invoke< int >();
	}

	detour* detour_PM_GetSprintLeft;
	int hook_PM_GetSprintLeft(
		playerState_s *ps, 
		const int gametime
	) {
		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kInfiniteStamina ) && IsPsFromLocalClient( ps ) )
		{
			return 8000;
		}

		return detour_PM_GetSprintLeft->invoke< int >( ps, gametime );
	}


	detour* detour_PM_Accelerate;
	void hook_PM_Accelerate(
		playerState_s* ps, 
		pml_t* pml, 
		const float* wishdir, 
		double wishspeed, 
		double accel
	) {
		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementSpeed ) && IsPsFromLocalClient( ps ) )
		{
			accel = accel * ( 1.0f + ( float )menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementSpeed ) );
			wishspeed = wishspeed * ( 1.0f + ( float )menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementSpeed ) );
		}

		detour_PM_Accelerate->invoke( ps, pml, wishdir, wishspeed, accel );
	}

	detour* detour_PmoveSingle;
	void hook_PmoveSingle( 
		pmove_t *pm 
	) {
		if ( ! IsPsFromLocalClient( pm->ps ) )
		{
			goto end;
		}

		*( char* )( *( int* )0x20EB5C4 + 8 ) = ! menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kImproveFps );
		*( char* )( *( int* )0xF40488 + 8 ) = ! menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kImproveFps );
		*( int* )( *( int* )0x20EB5CC + 8 ) = menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kImproveFps ) + 1;
		*( int* )( *( int* )0x18D9B8C + 8 ) = menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kUncapFps ) ? 333 : 60;
		*( char* )( *( int* )0x12EEBB0 + 8 ) = menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMissileMacross );
		*( char* )( *( int* )0x12EE544 + 8 ) = ! menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kDisableActorThinking );
		*( char* )( *( int* )0x12EE54C + 8 ) = ! menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kDisableActorSpawning );
		*( float* )( *( int* )0x8477D4 + 8 ) = menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kLeftHand ) ? 10.0f : 0.0f;
		*( float* )( *( int* )0x830DB0 + 8 ) = ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kFieldOfView ) ? ( 1.0f + ( float )menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kFieldOfView ) / 10.0f ) : 1.0f );

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kBackflip ) )
		{
			*( float* )( *( int* )0x1EC86FC + 8 ) = 360.0;
			*( float* )( *( int* )0x1EC86F8 + 8 ) = 360.0;
		}

		switch( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementType ) )
		{
			case 1:
				pm->ps->pm_type = PM_NOCLIP;
				break;
			case 2:
				pm->ps->pm_type = PM_UFO;
				break;
		}
		
		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementTypeBind ) && menu::menu_ui.is_movement_type_bind_active ) 
		{
			switch( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementTypeBind ) )
			{
				case 1:
					pm->ps->pm_type = PM_NOCLIP;
					break;
				case 2:
					pm->ps->pm_type = PM_UFO;
					break;
			}
		}
		
	end:
		detour_PmoveSingle->invoke( pm );
		
		*( float* )( *( int* )0x1EC86FC + 8 ) = 70.0;
		*( float* )( *( int* )0x1EC86F8 + 8 ) = 70.0;
	}

	detour* detour_Content_DoWeHaveContentPack;
	bool hook_Content_DoWeHaveContentPack( 
		int contentPack 
	) {
		
		switch( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kContentPack ) )
		{
			case 1:
				if( contentPack == 16777216 )
				{
					return true;
				}
				break;
			case 2:
				return true;
				break;
		}

		if ( contentPack == 2 )
		{
			return true;
		}
	
		int contentPacks = *( int* )( 0x6AA878 );
		if ( contentPacks <= 0 )
		{
			return false;
		}

		int count = 0;
		int iterator;
		int* table  = ( int* )( 0x181B930 );
		for ( iterator = 0; table[ iterator ] != contentPack; iterator += 34 )
		{
			if ( ++count >= contentPacks )
			{
				return false;
			}
		}

		return *( unsigned char* )( 0x181B934 + 136 * count );
	}

	detour* detour_R_AddDObjToScene;
	void hook_R_AddDObjToScene(
		DObj* obj, 
		cpose_t* pose, 
		unsigned int entnum, 
		unsigned int renderFxFlags, 
		float* lightingOrigin, 
		double materialTime
	) {
		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kSpinWorld ) && GetEntity( entnum )->s.eType != ET_PLAYER && GetEntity( entnum )->s.eType != ET_ACTOR && GetEntity( entnum )->s.eType != ET_ITEM )
		{
			pose->angles[ 0 ] = spinning_stuff_angle;
			pose->angles[ 1 ] = spinning_stuff_angle;
			pose->angles[ 2 ] = spinning_stuff_angle;
		}
		
		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kSpinItems ) && GetEntity( entnum )->s.eType == ET_ITEM )
		{
			pose->angles[ 0 ] = 0;
			pose->angles[ 1 ] = spinning_stuff_angle;
			pose->angles[ 2 ] = 0;
		}

		detour_R_AddDObjToScene->invoke( obj, pose, entnum, renderFxFlags, lightingOrigin, materialTime );
	}
	
	detour* detour_R_AddDObjSurfacesCamera;
	void hook_R_AddDObjSurfacesCamera(
		GfxSceneEntity* sceneEnt, 
		unsigned int lightingHandle, 
		unsigned int primaryLightIndex, 
		GfxDrawSurf** drawSurfs, 
		GfxDrawSurf** lastDrawSurfs
	) {
		// if ( sceneEnt->info.pose->eType == ET_Actor && Vars.Actors.GlowWallhack ) 
		// {
		//  	R_SetThermalView(1, Material_RegisterHandle3("gfx_laser_light"));
		// }

		detour_R_AddDObjSurfacesCamera->invoke( sceneEnt, lightingHandle, primaryLightIndex, drawSurfs, lastDrawSurfs );

		//R_SetThermalView(0, Material_RegisterHandle3("m/thermalbody_default"));
	}

	detour* detour_G_Damage;
	void hook_G_Damage( gentity_s *targ, gentity_s *inflictor, gentity_s *attacker, const float *dir, const float *point, int damage, int dFlags, int mod, Weapon *iweapon, bool isAlternate, hitLocation_t hitLoc, unsigned int modelIndex, unsigned int partName )
	{
		if( targ == GetEntity( CG_GetClientNumForLocal( LOCAL_CLIENT_0 ) ) && menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kGodMode ) )
		{
			return;
		}
		
		if( MOD_FALLING == mod && targ == GetEntity( CG_GetClientNumForLocal( LOCAL_CLIENT_0 ) ) && menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kNoFallDamage ) )
		{
			return;
		}

		detour_G_Damage->invoke( targ, inflictor, attacker, dir, point, damage, dFlags, mod, iweapon, isAlternate, hitLoc, modelIndex, partName );
	}

	void ShaderCheckAndEdit(
		detour* detour,
		ScreenPlacement *scrPlace,
		double x,
		double y,
		double w,
		double h,
		int horzAlign,
		int vertAlign,
		double s1,
		double t1,
		double s2, 
		double t2, 
		const float *color,
		Material *material
	) {
		if( ! menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kCustomMw3MainMenu ) )
		{
			detour->invoke( scrPlace, x, y, w, h, horzAlign, vertAlign, s1, t1, s2, t2, color, material );
			
			return;
		}
	
		if( ! strcmp( material->info.name, "mw2_main_cloud_overlay" ) ) 
		{
			if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuColor ) )
			{
				color = ( float* )&menu::ColorIndexWithNoneToColor( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuColor ) );
			}

			if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuRemoveSmoke ) )
			{
				return;
			}
		}

		if( ! strcmp( material->info.name, "background_image_blur_less" ) || ! strcmp( material->info.name, "background_image" ) )
		{		
			if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuColor ) )
			{
				color = ( float* )&menu::ColorIndexWithNoneToColor( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuColor ) );
			}

			if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuImage ) )
			{
				material = Material_RegisterHandle( menu::main_menu_materials[ menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuImage ) ], 0 );
			}

			if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMainMenuAnimation ) )
			{
				w += 64;

				double current_percent = ( Sys_Milliseconds() % 10000 / 5000.0 );

				if( current_percent <= 1.0 )
				{
					x += 64.0 * current_percent - 64.0;
				}
				else
				{
					x += 64.0 * ( 1.0 - ( current_percent - 1.0 ) ) - 64.0;
				}
			}
		}

		detour->invoke( scrPlace, x, y, w, h, horzAlign, vertAlign, s1, t1, s2, t2, color, material );
	}

	detour* detour_CL_DrawStretchPicWithoutSplitScreenScaling;
	void hook_CL_DrawStretchPicWithoutSplitScreenScaling(
		ScreenPlacement *scrPlace,
		double x,
		double y,
		double w,
		double h,
		int horzAlign,
		int vertAlign,
		double s1,
		double t1,
		double s2, 
		double t2, 
		const float *color,
		Material *material
	) {
		ShaderCheckAndEdit( detour_CL_DrawStretchPicWithoutSplitScreenScaling, scrPlace, x, y, w, h, horzAlign, vertAlign, s1, t1, s2, t2, color, material );
	}
		
	detour* detour_CL_DrawStretchPic;
	void hook_CL_DrawStretchPic(
		ScreenPlacement *scrPlace,
		double x,
		double y,
		double w,
		double h,
		int horzAlign,
		int vertAlign,
		double s1,
		double t1,
		double s2, 
		double t2, 
		const float *color,
		Material *material
	) {
		ShaderCheckAndEdit( detour_CL_DrawStretchPic, scrPlace, x, y, w, h, horzAlign, vertAlign, s1, t1, s2, t2, color, material );
	}
	
	detour* detour_BG_GetViewmodelWeapon;
	Weapon* hook_BG_GetViewmodelWeapon(
		Weapon* retstr,
		int ps
	) {
		Weapon* ret = detour_BG_GetViewmodelWeapon->invoke< Weapon* >( retstr, ps );

		WeaponDef* weapon_def = bg_weaponDefs[ ret->data ];

		if( weapon_def == NULL )
		{
			return ret;
		}

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kSpoofCamo ) )
		{
			switch( weapon_def->weapClass ) // doesnt prevent bugs such as defaultweapon rendering in a fucked model as its still a rifle but no camos
			{
				case WEAPCLASS_RIFLE:
				case WEAPCLASS_SNIPER:
				case WEAPCLASS_MG:
				case WEAPCLASS_SMG:
				case WEAPCLASS_SPREAD:
					uint32_t lower_bits = ret->data & ( ( 1 << 8 ) - 1 );
					uint32_t upper_bits = ret->data & ~( ( 1 << 12 ) - 1 ); 
					uint32_t camo_bits = ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kSpoofCamo ) & 0xF ) << 8; 

					ret->data = lower_bits | camo_bits | upper_bits;
					break;
			}
		}

		return ret;
	}
	
	detour* detour_PM_GroundTrace;
	void hook_PM_GroundTrace( 
		pmove_t *pm, 
		pml_t *pml 
	) {
		detour_PM_GroundTrace->invoke( pm, pml );
		
		if( ! IsPsFromLocalClient( pm->ps ) )
		{
			return;
		}

		if ( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementType ) == 3 )
		{    
			pml->groundPlane = 1;
			pml->walking = 1;
		}
		
		if( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementTypeBind ) == 3 && menu::menu_ui.is_movement_type_bind_active ) 
		{
			pml->groundPlane = 1;
			pml->walking = 1;
		}
	}

	void InitializeHooks(
		void
	) {
		detour_BG_GetWeaponFireType = new detour( static_cast< int >( 0x2C1E48 ), hook_BG_GetWeaponFireType );
		detour_BG_GetDamage = new detour( static_cast< int >( 0x2C14C8 ), hook_BG_GetDamage );
		detour_BG_GetSpreadForWeapon = new detour( static_cast< int >( 0x2BF460 ), hook_BG_GetSpreadForWeapon );
		detour_BG_GetClipSize = new detour( static_cast< int >( 0x2C0B80 ), hook_BG_GetClipSize );
		detour_BG_ReloadEmptyTime = new detour( static_cast< int >( 0x2C49A0 ), hook_BG_ReloadEmptyTime );
		detour_BG_ReloadTime = new detour( static_cast< int >( 0x2C48C4 ), hook_BG_ReloadTime );
		detour_BG_ReloadAddTime = new detour( static_cast< int >( 0x2C4DC4 ), hook_BG_ReloadAddTime );
		detour_BG_GetFireTime = new detour( static_cast< int >( 0x2C4268 ), hook_BG_GetFireTime );
		detour_BG_IsArmorPiercing = new detour( static_cast< int >( 0x2C20B4 ), hook_BG_IsArmorPiercing );
		detour_BG_WeaponBlocksProne = new detour( static_cast< int >( 0x2BDED4 ), hook_BG_WeaponBlocksProne );
		detour_BG_IsBoltAction = new detour( static_cast< int >( 0x2C29E0 ), hook_BG_IsBoltAction );
		detour_BG_CalculateWeaponMovement = new detour( static_cast< int >( 0x2CDD80 ), hook_BG_CalculateWeaponMovement );
		detour_BG_CalculateViewMovement_VerticalBobFactor = new detour( static_cast< int >( 0x2CF698 ), hook_BG_CalculateViewMovement_VerticalBobFactor );
		detour_BG_CalculateViewMovement_HorizontalBobFactor = new detour( static_cast< int >( 0x2CF848 ), hook_BG_CalculateViewMovement_HorizontalBobFactor );
		detour_BG_WeaponIsDualWield = new detour( static_cast< int >( 0x2CD0CC ), hook_BG_WeaponIsDualWield );
		detour_BG_GetViewmodelWeapon = new detour( static_cast< int >( 0x2BCA50 ), hook_BG_GetViewmodelWeapon );
		
		detour_CG_DrawPlayerWeaponAmmoClipGraphic = new detour( static_cast< int >( 0x017560 ), hook_CG_DrawPlayerWeaponAmmoClipGraphic );
		detour_CG_FireWeapon = new detour( static_cast< int >( 0x06D574 ), hook_CG_FireWeapon );

		detour_UI_AssetCache = new detour( static_cast< int >( 0x254E40 ), hook_UI_AssetCache );

		detour_Menu_PaintAll_Internal = new detour( static_cast< int >( 0x2625E0 ), hook_Menu_PaintAll_Internal );

		detour_sys_io_cellPadGetData = new detour( static_cast< int >( 0x4BC6CC ), hook_sys_io_cellPadGetData );
		
		detour_PM_GroundTrace = new detour( static_cast< int >( 0x2A9780 ), hook_PM_GroundTrace );
		detour_PM_GetSprintLeft = new detour( static_cast< int >( 0x2A4350 ), hook_PM_GetSprintLeft );
		detour_PM_Accelerate = new detour( static_cast< int >( 0x2A6278 ), hook_PM_Accelerate );

		detour_PmoveSingle = new detour( static_cast< int >( 0x2AB640 ), hook_PmoveSingle );

		detour_Content_DoWeHaveContentPack = new detour( static_cast< int >( 0x1D30F0 ), hook_Content_DoWeHaveContentPack );
	
		detour_Bullet_Fire = new detour( static_cast< int >( 0x12E2D8 ), hook_Bullet_Fire );
	
		detour_Weapon_Throw_Grenade = new detour( static_cast< int >( 0x18D238 ), hook_Weapon_Throw_Grenade );
	
		detour_CL_InitCGame = new detour( static_cast< int >( 0x75518 ), hook_CL_InitCGame );
		detour_CL_DrawStretchPic = new detour( static_cast< int >( 0x74E50 ), hook_CL_DrawStretchPic );
		detour_CL_DrawStretchPicWithoutSplitScreenScaling = new detour( static_cast< int >( 0x74F64 ), hook_CL_DrawStretchPicWithoutSplitScreenScaling );
	
		detour_R_AddDObjToScene = new detour( static_cast< int >( 0x35F308 ), hook_R_AddDObjToScene );
		detour_R_AddDObjSurfacesCamera = new detour( static_cast< int >( 0x3612B0 ), hook_R_AddDObjSurfacesCamera );
	
		detour_G_Damage = new detour( static_cast< int >( 0x13F9B0 ), hook_G_Damage );
	}
	
	void DestroyHooks(
		void 
	) {
		detour_BG_GetWeaponFireType->~detour();
		detour_BG_GetDamage->~detour();
		detour_BG_GetSpreadForWeapon->~detour();
		detour_BG_GetClipSize->~detour();
		detour_BG_ReloadEmptyTime->~detour();
		detour_BG_ReloadTime->~detour();
		detour_BG_ReloadAddTime->~detour();
		detour_BG_GetFireTime->~detour();
		detour_BG_IsArmorPiercing->~detour();
		detour_BG_WeaponBlocksProne->~detour();
		detour_BG_IsBoltAction->~detour();
		detour_BG_CalculateWeaponMovement->~detour();
		detour_BG_CalculateViewMovement_VerticalBobFactor->~detour();
		detour_BG_CalculateViewMovement_HorizontalBobFactor->~detour();
		detour_BG_WeaponIsDualWield->~detour();
		detour_BG_GetViewmodelWeapon->~detour();

		detour_CG_FireWeapon->~detour();
		detour_CG_DrawPlayerWeaponAmmoClipGraphic->~detour();

		detour_UI_AssetCache->~detour();

		detour_Menu_PaintAll_Internal->~detour();

		detour_sys_io_cellPadGetData->~detour();
		
		detour_PM_GroundTrace->~detour();
		detour_PM_GetSprintLeft->~detour();
		detour_PM_Accelerate->~detour();

		detour_PmoveSingle->~detour();
    
		detour_Content_DoWeHaveContentPack->~detour();
    
		detour_Bullet_Fire->~detour();
    
		detour_Weapon_Throw_Grenade->~detour();
		
		detour_CL_InitCGame->~detour();
		detour_CL_DrawStretchPic->~detour();
		detour_CL_DrawStretchPicWithoutSplitScreenScaling->~detour();
		
		detour_R_AddDObjToScene->~detour();
		detour_R_AddDObjSurfacesCamera->~detour();

		detour_G_Damage->~detour();
	}
}
