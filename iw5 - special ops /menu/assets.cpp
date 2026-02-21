#include "menu.hpp"

game::Material* material_list_[ menu::MatieralNameList::kMaterialListLast ] = { NULL };
game::Font_s* font_list_[ menu::FontNameList::kFontListLast ] = { NULL };

namespace menu
{
	game::Material* GetMaterial(
		MatieralNameList material_index 
	) {
		return material_list_[ material_index ];
	}
	
	game::Font_s* GetFont(
		FontNameList font_index 
	) {
		return font_list_[ font_index ];
	}

	void LoadAssets( 
		void
	) {
		material_list_[ MatieralNameList::kMaterialWhite ] = game::Material_RegisterHandle( "white", 0 );
		material_list_[ MatieralNameList::kMaterialDecodedCharacters ] = game::Material_RegisterHandle( "fxMaterial", 0 ); // game::Material_RegisterHandle( "decode_characters", 0 );
		material_list_[ MatieralNameList::kMaterialDecodedCharactersGlow ] = game::Material_RegisterHandle( "fxGlowMaterial", 0 ); //game::Material_RegisterHandle( "decode_characters_glow", 0 );

		font_list_[ FontNameList::kFontBigFont ] = game::R_RegisterFont( "fonts/bigfont", 0 );
		font_list_[ FontNameList::kFontSmallFont ] = game::R_RegisterFont( "fonts/smallfont", 0 );
		font_list_[ FontNameList::kFontConsoleFont ] = game::R_RegisterFont( "fonts/consolefont", 0 );
		font_list_[ FontNameList::kFontBoldFont ] = game::R_RegisterFont( "fonts/boldfont", 0 );
		font_list_[ FontNameList::kFontNormalFont ] = game::R_RegisterFont( "fonts/normalfont", 0 );
		font_list_[ FontNameList::kFontExtraBigFont ] = game::R_RegisterFont( "fonts/extrabigfont", 0 );
		font_list_[ FontNameList::kFontObjectiveFont ] = game::R_RegisterFont( "fonts/objectivefont", 0 );
		font_list_[ FontNameList::kFontHudBigFont ] = game::R_RegisterFont( "fonts/hudbigfont", 0 );
		font_list_[ FontNameList::kFontHudSmallFont ] = game::R_RegisterFont( "fonts/hudsmallfont", 0 );
	}
}