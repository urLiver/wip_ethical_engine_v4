#pragma once

#include "structs.hpp"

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
	
	std::vector< std::string > GetColorNameList( 
		void
	);

	rgba ColorIndexWithNoneToColor( 
		int color_index 
	);

	std::vector< std::string > GetColorNameListWithNone( 
		void
	);

	std::vector< std::string > GetNamesForMainMenuMaterials( 
		void
	);

	std::vector< std::string > GetMaterialNamesForMainMenuMaterials( 
		void
	);
}

#include "assets.hpp"
#include "ui_components.hpp"
#include "ui.hpp"