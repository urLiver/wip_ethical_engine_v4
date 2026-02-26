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
	
	void ui::AddButton( 
		UiElementIndex index,
		const char* display_text,
		void( *on_click )()
	) {
		point keys( sub_menu_, scroll_ );

		ui_element_keys_[ index ] = keys;

		ui_elements_[ keys.x ][ keys.y ] = new ui_button( display_text, on_click );

		scroll_++;
	}

	void ui::AddBool( 
		UiElementIndex index,
		const char* display_text,
		int default_value,
		void( *on_click )()
	) {
		point keys( sub_menu_, scroll_ );

		ui_element_keys_[ index ] = keys;

		ui_elements_[ keys.x ][ keys.y ] = new ui_bool( display_text, default_value, on_click );

		scroll_++;
	}
	
	void ui::AddSelector( 
		UiElementIndex index,
		const char* display_text,
		const char** value_strings,
		size_t value_string_size,
		int default_value,
		void( *on_click )(),
		void( *on_change )()
	) {
		point keys( sub_menu_, scroll_ );

		ui_element_keys_[ index ] = keys;

		ui_elements_[ keys.x ][ keys.y ] = new ui_selector( display_text, default_value, value_strings, value_string_size, on_click, on_change );

		scroll_++;
	}

	void ui::AddVectorSelector( 
		UiElementIndex index,
		const char* display_text,
		std::vector< std::string > value_strings,
		int default_value,
		void( *on_click )(),
		void( *on_change )()
	) {
		point keys( sub_menu_, scroll_ );

		ui_element_keys_[ index ] = keys;

		ui_elements_[ keys.x ][ keys.y ] = new ui_selector_vector( display_text, default_value, value_strings, on_click, on_change );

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
		AddSelector( UiElementIndex::kWeaponFireType, "Weapon Fire Type", weapon_fire_types, weapon_fire_types_size );
		AddBool( UiElementIndex::kInfiniteDamage, "One Shots" );
		AddBool( UiElementIndex::kNoSpread, "No Spread" );
		AddBool( UiElementIndex::kNoBob, "No Bob" );
		AddBool( UiElementIndex::kNoSway, "No Sway" );
		AddBool( UiElementIndex::kNoRecoil, "No Recoil" );
		AddBool( UiElementIndex::kNoShootingCooldown, "No Shooting Cooldown" );
		AddBool( UiElementIndex::kInstantReload, "Instant Reload" );
		AddBool( UiElementIndex::kBottomlessClip, "Bottomless Clip" );
		AddBool( UiElementIndex::kAlwaysArmorPiercing, "Always Armor Piercing" );
		AddBool( UiElementIndex::kUnblockBlockedProne, "Unblock blocked Prone" );
		AddBool( UiElementIndex::kOnlyBoltAction, "Only Bolt Action" );
		AddBool( UiElementIndex::kAkimboPistols, "Akimbo Pistols" );
		AddVectorSelector( UiElementIndex::kFireGrenades, "Fire Grenades", { "None" } );
		AddVectorSelector( UiElementIndex::kGiveWeapon, "Give Weapon", { "None" }, 0, game::GiveWeapon );

		SetDisplayPosition( 150, 50 );
		AddTitle( "Rendering" );
		AddSelector( UiElementIndex::kFieldOfView, "Field of View", field_of_view_values, field_of_view_values_size );
		AddBool( UiElementIndex::kLeftHand, "Left Hand" );
		// Actor ESP ( ESP will be csgo style, showing a human and health in percentage and below a weapon with maybe bones then also if enemy is offscreen it will draw a icon for that but the icon should be very little maybe 5 x 5 )
		// ESP when Downed
		// actor chams / glow wallhack
		// Dog ESP
		// Item ESP
		// Nade ESP
		// Local ( just colored hands and viewmodel )
		// Information ( Ping, FPS, Actor Count, Temps again top right as there is nothing that blocks it view wise )
		// Custom Radar ( replaces normal ones, more clean style wise )
		// Fullbright ( idk but increases fps so )
		// Trippy Mode ( red but strenght can be changed ( level 1, 2, 3 ) ) 
		// Impact Markers ( same as on aw, 2d x or 3d box )
		// Tracers ( just normal line traces )
		// Kill Effect ( unsure but spawning an fx on actor death could be cool such as the money drop fx )
		// Trails ( thinking about playing the javelin or missile trace thing on the boots )
		// Slenderman ( make enemy model talls asf if possibile )
		// laser
		// better laser
		// rainbow laser

		SetDisplayPosition( 270, 50 );
		AddTitle( "Player" );
		AddBool( UiElementIndex::kGodMode, "God Mode" );
		AddSelector( UiElementIndex::kMovementType, "Movement Type", movement_types, movement_types_size );
		AddSelector( UiElementIndex::kMovementTypeBind, "Bind ( \u0016 )", movement_types, movement_types_size );
		AddBool( UiElementIndex::kNoFallDamage, "No Fall Damage" );
		AddBool( UiElementIndex::kInfiniteStamina, "Infinite Stamina" );
		AddSelector( UiElementIndex::kMovementSpeed, "Movement Speed", movement_speeds, movement_speeds_size );
		AddBool( UiElementIndex::kBackflip, "Backflip" );
		AddBool( UiElementIndex::kDoubleThrownGrenades, "Double Thrown Grenades" );
		
		SetDisplayPosition( 390, 50 );
		AddTitle( "Misc" );
		AddSelector( UiElementIndex::kContentPack, "Content Packs", content_packs, content_packs_size );
		AddBool( UiElementIndex::kSpinItems, "Spin Items" );
		AddBool( UiElementIndex::kSpinWorld, "Spin World" );
		AddBool( UiElementIndex::kDontUseCash, "Dont use Cash" );
		AddSelector( UiElementIndex::kSpoofCamo, "Spoof Camo", spoof_camos, spoof_camos_size );
		AddBool( UiElementIndex::kUncapFps, "Uncap FPS" );
		AddBool( UiElementIndex::kImproveFps, "Improve FPS" );
		AddBool( UiElementIndex::kMissileMacross, "Missile Macross" );
		AddBool( UiElementIndex::kDisableActorThinking, "Disable Actor Thinking" );
		AddBool( UiElementIndex::kDisableActorSpawning, "Disable Actor Spawning" );
		// rain rockets  array => second thread type shit
		// quit game
		// inject gsc
		// load invasion by name
		// custom levels up to level 80 using emblems as icons
		
		SetDisplayPosition( 510, 50 );
		AddTitle( "Style" );
		AddSelector( UiElementIndex::kMenuTheme, "Menu Theme", color_names, color_names_size, 0 );
		AddSelector( UiElementIndex::kEspVisibile, "ESP Visibile", color_names, color_names_size, 5 ); /* implement */
		AddSelector( UiElementIndex::kEspInvisibile, "ESP Invisibile", color_names, color_names_size, 6 );/* implement */
		AddSelector( UiElementIndex::kEspDowned, "ESP Downed", color_names, color_names_size, 3 );/* implement */
		AddSelector( UiElementIndex::kEspItems, "ESP Items", color_names, color_names_size, 1 );/* implement */
		AddBool( UiElementIndex::kCustomMw3MainMenu, "Custom MW3 Main Menu" );
		AddSelector( UiElementIndex::kMainMenuColor, "Color", color_names_with_none, color_names_with_none_size, 0 );
		AddSelector( UiElementIndex::kMainMenuImage, "Image", main_menu_material_names, main_menu_material_names_size, 0 );
		AddBool( UiElementIndex::kMainMenuAnimation, "Animated" );
		AddBool( UiElementIndex::kMainMenuRemoveSmoke, "Remove Smoke" );
		
		sub_menu_ = 0;
		old_sub_menu_ = 0;
		scroll_ = 0;
		old_scroll_ = 0;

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

	bool ui::IsOpen(
		void
	) {
		return ( open_ && animation_menu_alpha_ != 0.0 );
	}
}