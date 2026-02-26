#pragma once

#include "structs.hpp"
#define WEAK __declspec( selectany )

namespace menu 
{
	#define PAD_LEFT ( 1 << 7 )
	#define PAD_RIGHT ( 1 << 5 )
	#define PAD_DOWN ( 1 << 6 )
	#define PAD_UP ( 1 << 4 )
	#define PAD_CROSS ( 1 << 14 )
	#define PAD_SQUARE ( 1 << 15 )
	#define PAD_CIRCLE ( 1 << 13 )
	#define PAD_TRIANGLE ( 1 << 12 )
	#define PAD_R1 ( 1 << 11 )
	#define PAD_R2 ( 1 << 9 )
	#define PAD_R3 ( 1 << 2 )
	#define PAD_L1 ( 1 << 10 )
	#define PAD_L2 ( 1 << 8 )
	#define PAD_L3 ( 1 << 1 )
	#define PAD_START ( 1 << 3 )
	#define PAD_SELECT ( 1 << 0 )

	#define MATH_CLAMP( value, min, max )  ( ( ( value ) > ( max ) ) ? ( max ) : ( ( ( value ) < ( min ) ) ? ( min ) : ( value ) ) )
	
	rgba ColorIndexToColor( 
		int color_index
	);
	
	rgba ColorIndexWithNoneToColor( 
		int color_index 
	);

	WEAK const char* color_names[ ] = { "Default", "Default 2", "Blue", "Cyan", "Green", "Red", "Yellow", "Orange", "Purple", "Pink", "Lime", "Teal", "Aqua", "Mint", "Gold", "Silver", "Bronze", "Amber", "Coral", "Magenta", "Violet", "Indigo", "Navy", "Sky", "Neon Green", "Neon Blue", "Dark Red", "Dark Blue", "Dark Green", "Royal Blue", "White", "Black" };
	WEAK size_t color_names_size = sizeof( color_names ) / sizeof( *color_names );

	WEAK const char* color_names_with_none[ ] = { "None", "Default", "Default 2", "Blue", "Cyan", "Green", "Red", "Yellow", "Orange", "Purple", "Pink", "Lime", "Teal", "Aqua", "Mint", "Gold", "Silver", "Bronze", "Amber", "Coral", "Magenta", "Violet", "Indigo", "Navy", "Sky", "Neon Green", "Neon Blue", "Dark Red", "Dark Blue", "Dark Green", "Royal Blue" };
	WEAK size_t color_names_with_none_size = sizeof( color_names_with_none ) / sizeof( *color_names_with_none );

	WEAK const char* main_menu_materials[ ] = { "", "levelshot_mw3_intro_dest_alpha_masked", "levelshot_mw3_ny_manhattan_dest_alpha_masked", "levelshot_mw3_ny_harbor_dest_alpha_masked", "levelshot_mw3_intro_dest_alpha_masked", "levelshot_mw3_hijack_dest_alpha_masked", "levelshot_mw3_warlord_dest_alpha_masked", "levelshot_mw3_london_dest_alpha_masked", "levelshot_mw3_hamburg_dest_alpha_masked", "levelshot_mw3_payback_dest_alpha_masked", "levelshot_mw3_paris_dest_alpha_masked", "levelshot_mw3_paris_ac130_dest_alpha_masked", "levelshot_mw3_prague_dest_alpha_masked", "levelshot_mw3_prague2_dest_alpha_masked", "levelshot_mw3_castle_dest_alpha_masked", "levelshot_mw3_berlin_dest_alpha_masked", "levelshot_mw3_rescue_dest_alpha_masked", "levelshot_mw3_dubai_dest_alpha_masked" };

	WEAK const char* main_menu_material_names[ ] = { "None", "Intro", "NY Manhattan", "NY Harbor", "Intro 2", "Hijack", "Warlord", "London", "Hamburg", "Payback", "Paris", "Paris AC130", "Prague", "Prague 2", "Castle", "Berlin", "Rescue", "Dubai" };
	WEAK size_t main_menu_material_names_size = sizeof( main_menu_material_names ) / sizeof( *main_menu_material_names );

	WEAK const char* weapon_fire_types[ ] = { "Default", "Single Fire", "Burst Fire ( 2x )", "Burst Fire ( 3x )", "Burst Fire ( 4x )", "Full Auto" };
	WEAK size_t weapon_fire_types_size = sizeof( weapon_fire_types ) / sizeof( *weapon_fire_types );

	WEAK const char* field_of_view_values[ ] = { "Default", "x1.1", "x1.2", "x1.3", "x1.4", "x1.5", "x1.6", "x1.7", "x1.8", "x1.9", "x2.0" };
	WEAK size_t field_of_view_values_size = sizeof( field_of_view_values ) / sizeof( *field_of_view_values );

	WEAK const char* movement_types[ ] = { "Default", "No-Clip", "Ufo", "Walk on Air" };
	WEAK size_t movement_types_size = sizeof( movement_types ) / sizeof( *movement_types );

	WEAK const char* movement_speeds[ ] = { "Default", "x2", "x3", "x4" };
	WEAK size_t movement_speeds_size = sizeof( movement_speeds ) / sizeof( *movement_speeds );
	
	WEAK const char* content_packs[ ] = { "Default", "Chaos Mods", "All" };
	WEAK size_t content_packs_size = sizeof( content_packs ) / sizeof( *content_packs );

	WEAK const char* spoof_camos[ ] = { "None", "Classic", "Snow", "Multi", "Urban", "Hex", "Choco", "Snake", "Blue", "Red", "Autumn", "Gold", "Marine", "Winter" };
	WEAK size_t spoof_camos_size = sizeof( spoof_camos ) / sizeof( *spoof_camos );
}

#include "assets.hpp"
#include "ui_components.hpp"
#include "ui.hpp"
#include "visuals.hpp"