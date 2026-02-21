#pragma once

#include "game.hpp"

#include "..\menu\menu.hpp"

namespace game
{
	typedef enum DrawingRect : int
	{
		kCenterScreenRect = 0,
		kFullScreenRect = 4,
	} DrawingRect;

	typedef enum TextStyle : int
	{
		kStyleNone = 0,
		kStyleDropShadow = 3
	} TextStyle;

	typedef enum HorizontalTextAlignment : int
	{
		kHorizontalAlignmentLeft,
		kHorizontalAlignmentRight,
		kHorizontalAlignmentCenter
	} HorizontalTextAlignment;

	typedef enum VerticalTextAlignment : int
	{
		kVerticalAlignmentTop,
		kVerticalAlignmentBottom,
		kVerticalAlignmentCenter
	} VerticalTextAlignment;
	
	WeaponDef* GetWeaponDef( 
		int weapon_id 
	);

    gentity_s* GetEntity( 
        int ent_num
    );
	
	bool IsPsFromLocalClient(
		const playerState_s* ps,
		LocalClientNum_t local_client_num = LOCAL_CLIENT_0
	);

	int wrapper_UI_TextWidth( 
		const char* text, 
		Font_s* font, 
		double scale 
	);

	int wrapper_UI_TextHeight( 
		Font_s* font, 
		double scale 
	);

	void wrapper_UI_DrawText( 
		const char* text, 
		menu::point rect, 
		Font_s* font, 
		double font_scale, 
		menu::rgba color, 
		HorizontalTextAlignment horizontal_alignment = HorizontalTextAlignment::kHorizontalAlignmentLeft, 
		VerticalTextAlignment vertical_alignment = VerticalTextAlignment::kVerticalAlignmentTop, 
		TextStyle style = TextStyle::kStyleNone, 
		DrawingRect drawing_rect = DrawingRect::kCenterScreenRect
	);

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
		HorizontalTextAlignment horizontal_alignment = HorizontalTextAlignment::kHorizontalAlignmentLeft, 
		VerticalTextAlignment vertical_alignment = VerticalTextAlignment::kVerticalAlignmentTop,
		TextStyle style = TextStyle::kStyleNone, 
		DrawingRect drawing_rect = DrawingRect::kCenterScreenRect,
		bool subtitle = false, 
		bool cinematic = false
	);

	void wrapper_UI_DrawHandlePic( 
		menu::rect rect, 
		menu::rgba color, 
		Material* material,
		DrawingRect drawing_rect = DrawingRect::kCenterScreenRect
	);

    void GiveWeapon(
		void
	);
}