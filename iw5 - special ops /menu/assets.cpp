#include "menu.hpp"

#include "..\utils\utils.hpp"

utils::table< game::Material* > material_table_;
utils::table< game::Font_s* > font_table_;

const char* loaded_materials[ ] = {
	"white",
	"objective_onscreen_arrow",
	"fxMaterial",
	"fxGlowMaterial"
};

const char* loaded_fonts[ ] = {
	"fonts/bigfont",
	"fonts/smallfont",
	"fonts/consolefont",
	"fonts/boldfont",
	"fonts/normalfont",
	"fonts/extrabigfont",
	"fonts/objectivefont",
	"fonts/hudbigfont",
	"fonts/hudsmallfont"
};

namespace menu
{
	game::Material* GetMaterial(
		const char* material_name
	) {
		return material_table_.Get( material_name );
	}

	game::Font_s* GetFont(
		const char* font_name
	) {
		return font_table_.Get( font_name );
	}

	void LoadAssets( 
		void
	) {
		size_t loaded_matierals_size = sizeof( loaded_materials ) / sizeof( *loaded_materials );
		for( size_t idx = 0; idx < loaded_matierals_size; idx++ )
		{
			material_table_.Insert( loaded_materials[ idx ], game::Material_RegisterHandle( loaded_materials[ idx ], 0 ) );
		}
		
		size_t loaded_fonts_size = sizeof( loaded_fonts ) / sizeof( *loaded_fonts );
		for( size_t idx = 0; idx < loaded_fonts_size; idx++ )
		{
			font_table_.Insert( loaded_fonts[ idx ], game::R_RegisterFont( loaded_fonts[ idx ], 0 ) );
		}
	}
}