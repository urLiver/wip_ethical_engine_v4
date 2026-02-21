#include "menu.hpp"

#include <cell.h>

namespace menu 
{
	ui menu_ui = ui();

	void ui::HandleInput( 
		void
	) {
		if( ! timer_.Ready() ) 
		{
			return;
		}
		
		if( ! open_ )
		{
			if( button_ & PAD_UP && button_ & PAD_CIRCLE )
			{
				timer_.Wait( 200 );

				open_ = true;

				AddAnimationDouble( 200, animation_menu_alpha_, 1.0 );
			}
			else if( button_ & PAD_LEFT && menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMovementTypeBind ) ) 
			{
				is_movement_type_bind_active = ! is_movement_type_bind_active;

				timer_.Wait( 250 );
			}

			return;
		}

		if( button_ & PAD_CIRCLE )
		{
			timer_.Wait( 200 );

			open_ = false;

			AddAnimationDouble( 200, animation_menu_alpha_, 0.0 );
		}
		else if( button_ & PAD_DOWN )
		{
			scroll_++;
			
			timer_.Wait( 200 );
				
			old_sub_menu_ = sub_menu_;
			
			animation_menu_scroll_ = 0.0;

			AddAnimationDouble( 200, animation_menu_scroll_, 1.0 );
			
			old_scroll_ = scroll_ - 1;

			if( ! ( scroll_ <= MAX_OPTIONS && ui_elements_[ sub_menu_ ][ scroll_ ] != NULL )  )
			{
				scroll_ = 0;
			}
		}
		else if( button_ & PAD_UP )
		{
			scroll_--;
			
			timer_.Wait( 200 );
				
			old_sub_menu_ = sub_menu_;
				
			animation_menu_scroll_ = 0.0;

			AddAnimationDouble( 200, animation_menu_scroll_, 1.0 );
			
			old_scroll_ = scroll_ + 1;

			if( ! ( scroll_ >= 0 && ui_elements_[ sub_menu_ ][ scroll_ ] != NULL ) )
			{
				for( int idx = ( MAX_OPTIONS - 1 ); idx >= 0; idx-- )
				{
					if( ui_elements_[ sub_menu_ ][ idx ] != NULL )
					{
						scroll_ = idx;

						break;
					}
				}
			}
		}
		else if( button_ & PAD_L1 )
		{
			sub_menu_--;
			
			timer_.Wait( 200 );
			
			old_scroll_ = scroll_;
				
			scroll_ = 0;
			
			animation_menu_scroll_ = 0.0;

			AddAnimationDouble( 200, animation_menu_scroll_, 1.0 );

			if( sub_menu_ >= 0 )
			{
				old_sub_menu_ = sub_menu_ + 1;
			}
			else
			{
				old_sub_menu_ = 0;
				
				sub_menu_ = MAX_TITLES - 1;
			}
		}
		else if( button_ & PAD_R1 )
		{
			sub_menu_++;
			
			timer_.Wait( 200 );
				
			old_scroll_ = scroll_;

			scroll_ = 0;

			animation_menu_scroll_ = 0.0;

			AddAnimationDouble( 200, animation_menu_scroll_, 1.0 );

			if( sub_menu_ < MAX_TITLES )
			{
				old_sub_menu_ = sub_menu_ - 1;
			}
			else
			{
				old_sub_menu_ = MAX_TITLES - 1;

				sub_menu_ = 0;
			}
		}
		else if( button_ & PAD_CROSS )
		{
			timer_.Wait( 200 );
			
			if( ui_elements_[ sub_menu_ ][ scroll_ ] != NULL )
			{
				ui_elements_[ sub_menu_ ][ scroll_ ]->OnClick();
			}
		}
		else if( button_ & PAD_LEFT )
		{
			timer_.Wait( 200 );
			
			if( ui_elements_[ sub_menu_ ][ scroll_ ] != NULL )
			{
				ui_elements_[ sub_menu_ ][ scroll_ ]->OnDecrease();
			}
		}
		else if( button_ & PAD_RIGHT )
		{
			timer_.Wait( 200 );

			if( ui_elements_[ sub_menu_ ][ scroll_ ] != NULL )
			{
				ui_elements_[ sub_menu_ ][ scroll_ ]->OnIncrease();
			}
		}
	}

	void ui::RenderUi( 
		void
	) {
		if( ! open_ && animation_menu_alpha_ == 0.0 )
		{
			return;
		}
		
		text_focus_color = rgba( 1, 1.0 - animation_menu_scroll_, 1.0 - animation_menu_scroll_, animation_menu_alpha_ );
		text_inverted_focus_color = rgba( 1, animation_menu_scroll_, animation_menu_scroll_, animation_menu_alpha_ );
		outline_color = ColorIndexToColor( menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kMenuTheme ) );

		text_color.a = animation_menu_alpha_;
		background_color.a = animation_menu_alpha_ * 0.25;
		outline_color.a = animation_menu_alpha_;

		for( int i = 0; i < MAX_TITLES; i++ )
		{
			if( ui_titles_[ i ] != NULL )
			{
				ui_titles_[ i ]->OnRender();
			}

			for( int j = 0; j < MAX_OPTIONS; j++ )
			{
				if( ui_elements_[ i ][ j ] != NULL )
				{
					if( i == old_sub_menu_ && j == old_scroll_ )
					{
						ui_elements_[ i ][ j ]->UpdateColorIndex( 2 );
					}
					else  if( i == sub_menu_ && j == scroll_ )
					{
						ui_elements_[ i ][ j ]->UpdateColorIndex( 1 );
					}
					else
					{
						ui_elements_[ i ][ j ]->UpdateColorIndex( 0 );
					}

					ui_elements_[ i ][ j ]->OnRender();
				}
			}
		}
	}
	
	int ui::GetKeyValueByIndex(
		UiElementIndex index
	) {
		point array_key = GetArrayKeysByIndex( index );

		if( ui_elements_[ array_key.x ][ array_key.y ] == NULL )
		{
			return 0;
		}
		
		return ui_elements_[ array_key.x ][ array_key.y ]->GetValue();
	}
	point ui::GetArrayKeysByIndex(
		UiElementIndex index
	) {
		return ui_element_keys_[ index ];
	}

	void ui::AddTitle( 
		const char* display_text
	) {
		sub_menu_++;
		scroll_ = 0;

		ui_titles_[ sub_menu_ ] = new ui_title( display_text );
	}
	
	void ui::AddBool( 
		UiElementIndex index,
		const char* display_text,
		int default_value,
		void( *on_click )()
	) {
		point keys( sub_menu_, scroll_ );

		ui_element_keys_[ index ] =  keys;

		ui_elements_[ keys.x ][ keys.y ] = new ui_bool( display_text, default_value, on_click );

		scroll_++;
	}

	void ui::AddSelector( 
		UiElementIndex index,
		const char* display_text,
		std::vector< std::string > value_strings,
		int default_value,
		void( *on_click )(),
		void( *on_change )()
	) {
		point keys( sub_menu_, scroll_ );

		ui_element_keys_[ index ] =  keys;

		ui_elements_[ keys.x ][ keys.y ] = new ui_selector( display_text, default_value, value_strings, on_click, on_change );

		scroll_++;
	}

	void ui::SetupUi( 
		void
	) {
		for( int i = 0; i < MAX_TITLES; i++ )
		{
			ui_titles_[ i ] = NULL;

			for( int j = 0; j < MAX_OPTIONS; j++ )
			{
				ui_elements_[ i ][ j ];
			}
		}

		scroll_ = 0;
		old_scroll_ = 0;
		sub_menu_ = -1;
		old_sub_menu_ = 0;
		open_ = 0;

		text_color = rgba( 1, 1, 1, 0 );
		text_focus_color = rgba( 1, 0, 0, 0 );
		text_inverted_focus_color = rgba( 1, 0, 0, 0 );
		background_color = rgba( 0, 0, 0, 0 );
		outline_color = rgba( 125.0 / 255.0, 157.0 / 255.0, 254.0 / 255.0, 0 );
		
		animation_menu_alpha_ = 0.0;
		animation_menu_scroll_ = 0.0;
	
		SetDisplayPosition( 30, 50 );
		AddTitle( "Weapon" );
		AddSelector( UiElementIndex::kWeaponFireType, "Weapon Fire Type", { "Default", "Single Fire", "Burst Fire ( 2x )", "Burst Fire ( 3x )", "Burst Fire ( 4x )", "Full Auto" } );
		AddBool( UiElementIndex::kInfiniteDamage, "One Shots" );
		AddBool( UiElementIndex::kNoSpread, "No Spread" );
		AddBool( UiElementIndex::kNoBob, "No Bob" );
		AddBool( UiElementIndex::kNoSway, "No Sway" );
		AddBool( UiElementIndex::kNoRecoil, "No Recoil" );
		AddBool( UiElementIndex::kNoShootingCooldown, "No Shooting Cooldown" );
		AddBool( UiElementIndex::kDisableFroozenByWeapon, "No Froozen by Weapon" );
		AddBool( UiElementIndex::kInstantReload, "Instant Reload" );
		AddBool( UiElementIndex::kBottomlessClip, "Bottomless Clip" );
		AddBool( UiElementIndex::kAlwaysArmorPiercing, "Always Armor Piercing" );
		AddBool( UiElementIndex::kUnblockBlockedProne, "Unblock blocked Prone" );
		AddBool( UiElementIndex::kOnlyBoltAction, "Only Bolt Action" );
		AddBool( UiElementIndex::kAkimboPistols, "Akimbo Pistols" );
		AddSelector( UiElementIndex::kFireGrenades, "Fire Grenades", { "None" } );
		AddSelector( UiElementIndex::kGiveWeapon, "Give Weapon", { "None" }, 0, game::GiveWeapon );

		SetDisplayPosition( 150, 50 );
		AddTitle( "Rendering" );
		// FOV
		// Left Hand
		// Actor ESP
		// ESP when Downed
		// Dog ESP
		// Item ESP
		// Nade ESP
		// Local
		// Custom Radar
		// Fullbright
		// Trippy Mode 
		// Impact Markers
		// Tracers
		// Kill Effect
		// Trails
		// Slenderman ( make enemy model talls asf )
		// Remove Bloodoverlay => hook CL_Drawstrecthpic and do 

		SetDisplayPosition( 270, 50 );
		AddTitle( "Player" );
		AddBool( UiElementIndex::kGodMode, "God Mode" );
		AddSelector( UiElementIndex::kMovementType, "Movement Type", { "Default", "No-Clip", "Ufo", "Walk on Air" } );
		AddSelector( UiElementIndex::kMovementTypeBind, "Bind ( \u0016 )", { "Default", "No-Clip", "Ufo", "Walk on Air" } );
		AddBool( UiElementIndex::kNoFallDamage, "No Fall Damage" );
		AddBool( UiElementIndex::kInfiniteStamina, "Infinite Stamina" );
		AddSelector( UiElementIndex::kMovementSpeed, "Movement Speed", { "Default", "x2", "x3", "x4" } );
		AddBool( UiElementIndex::kBackflip, "Backflip" );
		AddBool( UiElementIndex::kDoubleThrownGrenades, "Double Thrown Grenades" );
		
		SetDisplayPosition( 390, 50 );
		AddTitle( "Misc" );
		AddSelector( UiElementIndex::kContentPack, "Content Packs", { "Default", "Chaos Mods", "All" } );
		AddBool( UiElementIndex::kSpinItems, "Spin Items" );
		AddBool( UiElementIndex::kSpinWorld, "Spin World" );
		AddBool( UiElementIndex::kDontUseCash, "Dont use Cash" );
		// Ragdoll Gravity ( Default and then up too 800 or -800 )
		// spoofcamo
		// Weapon material
		// laser
		// better laser
		// rainbow laser
		// triggerbot
		// anti aim
		// fakelag
		// uncap fps
		// improve fps
		// quit game
		// rain rockets  bool => second thread type shit
		// rockets too rain array 
		// Missile Macros => hook G_Firerocket
		// disable actors => hook ActorThink shit
		// disable actor spawn => hook spawn SpawnActor
		// kill acotrs on spawn => hook spawnactor and insta damage entity when spawning is done 

		SetDisplayPosition( 510, 50 );
		AddTitle( "Style" );
		AddSelector( UiElementIndex::kMenuTheme, "Menu Theme", GetColorNameList(), 0 );
		AddSelector( UiElementIndex::kEspVisibile, "ESP Visibile", GetColorNameList(), 5 ); /* implement */
		AddSelector( UiElementIndex::kEspInvisibile, "ESP Invisibile", GetColorNameList(), 6 );/* implement */
		AddSelector( UiElementIndex::kEspDowned, "ESP Downed", GetColorNameList(), 3 );/* implement */
		AddSelector( UiElementIndex::kEspItems, "ESP Items", GetColorNameList(), 1 );/* implement */
		AddBool( UiElementIndex::kCustomMw3MainMenu, "Custom MW3 Main Menu" );
		AddSelector( UiElementIndex::kMainMenuColor, "Color", GetColorNameListWithNone(), 0 );
		AddSelector( UiElementIndex::kMainMenuImage, "Image", GetNamesForMainMenuMaterials(), 0 );
		AddBool( UiElementIndex::kMainMenuAnimation, "Animated" );
		AddBool( UiElementIndex::kMainMenuRemoveSmoke, "Remove Smoke" );
		
		sub_menu_ = 0;
		old_sub_menu_ = 0;

		for( int i = 0; i < MAX_TITLES; i++ )
		{
			int temporary_height = 0;

			for( int j = 0; j < MAX_OPTIONS; j++ )
			{
				if( ui_elements_[ i ][ j ] != NULL )
				{
					temporary_height += ui_elements_[ i ][ j ]->GetRect().h;
				}
			}

			if( ui_titles_[ i ] != NULL )
			{
				ui_titles_[ i ]->SetOptionRectHeight( temporary_height );
			}
		}
	}

	void ui::UpdateButtons( 
		int button
	) {
		button_ = button;
	}

	bool ui::ButtonPressed(
		int button
	) {
		return button_ & button;
	}

	bool ui::IsOpen(
		void
	) {
		return ( open_ && animation_menu_alpha_ != 0.0 );
	}
}