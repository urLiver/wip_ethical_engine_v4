#pragma once

#include "..\game\game.hpp"

namespace menu
{
	game::Material* GetMaterial(
		const char* material_name
	);

	game::Font_s* GetFont(
		const char* font_name
	);

	void LoadAssets( 
		void
	);
}