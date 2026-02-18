#pragma once

#include "..\game\game.hpp"

namespace menu
{
	typedef enum MatieralNameList : int
	{
		kMaterialWhite,
		kMaterialDecodedCharacters,
		kMaterialDecodedCharactersGlow,
		kMaterialListLast
	} MatieralNameList;

	game::Material* GetMaterial(
		MatieralNameList material_index 
	);

	typedef enum FontNameList : int
	{
		kFontBigFont,
		kFontSmallFont,
		kFontConsoleFont,
		kFontBoldFont,
		kFontNormalFont,
		kFontExtraBigFont,
		kFontObjectiveFont,
		kFontHudBigFont,
		kFontHudSmallFont,
		kFontListLast
	} FontNameList;

	game::Font_s* GetFont(
		FontNameList font_index 
	);

	void LoadAssets( 
		void
	);
}