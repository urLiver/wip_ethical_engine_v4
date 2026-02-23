#include "game.hpp"

namespace game
{
	WeaponDef* GetWeaponDef( 
		int weapon_id 
	) {
		return *( game::WeaponDef** )( ( char* ) 0x1EC8984 + ( ( 4 * ( weapon_id ) ) & 0x3FC ) );
	}
	
    gentity_s* GetEntity( 
        int ent_num
    ) {
        return ( ( game::gentity_s* )( 0x10EEAD8 + ent_num * 0x270 ) );
    }

	bool IsPsFromLocalClient(
		const playerState_s* ps,
		LocalClientNum_t local_client_num
	) {
		return ( ps != NULL && ps->clientNum == CG_GetClientNumForLocal( local_client_num ) );
	}

	int wrapper_UI_TextWidth( 
		const char* text, 
		Font_s* font, 
		double scale 
	) {
		return UI_TextWidth( text, 0x7FFFFFFF, font, scale );
	}

	int wrapper_UI_TextHeight( 
		Font_s* font, 
		double scale 
	) {
		return UI_TextHeight( font, scale );
	}

	void wrapper_UI_DrawText( 
		const char* text, 
		menu::point rect, 
		Font_s* font, 
		double font_scale, 
		menu::rgba color, 
		HorizontalTextAlignment horizontal_alignment, 
		VerticalTextAlignment vertical_alignment,
		TextStyle style, 
		DrawingRect drawing_rect
	) {
		switch ( horizontal_alignment )
		{
			case HorizontalTextAlignment::kHorizontalAlignmentLeft:
				break;
			case HorizontalTextAlignment::kHorizontalAlignmentRight:
				rect.x -= wrapper_UI_TextWidth( text, font, font_scale );
				break;
			case HorizontalTextAlignment::kHorizontalAlignmentCenter: 
				rect.x -= ( wrapper_UI_TextWidth( text, font, font_scale ) / 2 );
				break;
		}
		
		switch ( vertical_alignment )
		{
			case VerticalTextAlignment::kVerticalAlignmentTop:
				rect.y += wrapper_UI_TextHeight( font, font_scale );
				break;
			case VerticalTextAlignment::kVerticalAlignmentBottom:
				break;
			case VerticalTextAlignment::kVerticalAlignmentCenter: 
				rect.y += ( wrapper_UI_TextHeight( font, font_scale ) / 2 );
				break;
		}

		UI_DrawText( ScrPlace_GetActivePlacement( LOCAL_CLIENT_0 ), text, 0x7FFFFFFF, font, rect.x, rect.y, drawing_rect, drawing_rect, font_scale, ( float* )&color, style );
	}

	void wrapper_UI_DrawText( 
		const char* text, 
		menu::point rect, 
		Font_s* font, 
		double font_scale, 
		menu::rgba color, 
		menu::rgba glow_color, 
		Material* fx_material, 
		Material* fx_material_glow, 
		int fx_birth_time, 
		int fx_letter_time, 
		int fx_decay_start_time, 
		int fx_decay_duration, 
		HorizontalTextAlignment horizontal_alignment, 
		VerticalTextAlignment vertical_alignment,
		TextStyle style, 
		DrawingRect drawing_rect,
		bool subtitle, 
		bool cinematic
	) {
		switch ( horizontal_alignment )
		{
			case HorizontalTextAlignment::kHorizontalAlignmentLeft:
				break;
			case HorizontalTextAlignment::kHorizontalAlignmentRight:
				rect.x -= wrapper_UI_TextWidth( text, font, font_scale );
				break;
			case HorizontalTextAlignment::kHorizontalAlignmentCenter: 
				rect.x -= ( wrapper_UI_TextWidth( text, font, font_scale ) / 2 );
				break;
		}
		
		switch ( vertical_alignment )
		{
			case VerticalTextAlignment::kVerticalAlignmentTop:
				rect.y += wrapper_UI_TextHeight( font, font_scale );
				break;
			case VerticalTextAlignment::kVerticalAlignmentBottom:
				break;
			case VerticalTextAlignment::kVerticalAlignmentCenter: 
				rect.y += ( wrapper_UI_TextHeight( font, font_scale ) / 2 );
				break;
		}

		UI_DrawTextWithGlow( ScrPlace_GetActivePlacement( LOCAL_CLIENT_0 ), text, 0x7FFFFFFF, font, rect.x, rect.y, drawing_rect, drawing_rect, font_scale, ( float* )&color, style, ( float* )&glow_color, subtitle, cinematic, fx_material, fx_material_glow, fx_birth_time, fx_letter_time, fx_decay_start_time, fx_decay_duration );
	}

	void wrapper_UI_DrawHandlePic( 
		menu::rect rect, 
		menu::rgba color, 
		Material* material,
		DrawingRect drawing_rect
	) {
		return UI_DrawHandlePic( ScrPlace_GetActivePlacement( LOCAL_CLIENT_0 ), rect.x, rect.y, rect.w, rect.h, drawing_rect, drawing_rect, ( float* )&color, material );
	}

    void GiveWeapon(
		void
	) {
        unsigned int weapon;
		std::string name = menu::menu_ui.GetKeyElementByIndex< menu::ui_selector_vector >( menu::UiElementIndex::kGiveWeapon )->GetCurrentValueString().c_str();

		if( name == "None" || name == "none" )
		{
			return;
		}
        
		if( ! GetWeaponIndexForName_Fucked( &weapon, name.c_str() ) )
		{
			return;
		}

		__int64 gentity = ( unsigned int )( 0x10EEAD8 + 0x270 * CG_GetClientNumForLocal( LOCAL_CLIENT_0 ) );

		G_GivePlayerWeapon_Fucked( *( unsigned int* )( gentity + 268 ), weapon, 0 );
		AddAmmo_Fucked( gentity, weapon, 0, G_GetNeededStartAmmo_Fucked( gentity, weapon, 0LL ), 1 );
    }
}