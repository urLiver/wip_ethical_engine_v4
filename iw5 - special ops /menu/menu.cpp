#include "menu.hpp"

namespace menu 
{
	rgba ColorIndexToColor( 
		int color_index 
	) {
		static rgba color_list[ ] = {
			rgba( 0.00, 0.55, 0.88, 1.0 ),
			rgba( 0.55, 0.88, 0.00, 1.0 ),
			rgba( 0.00, 0.47, 1.00, 1.0 ),
			rgba( 0.00, 1.00, 1.00, 1.0 ),
			rgba( 0.00, 0.78, 0.00, 1.0 ),
			rgba( 1.00, 0.00, 0.00, 1.0 ),
			rgba( 1.00, 1.00, 0.00, 1.0 ),
			rgba( 1.00, 0.55, 0.00, 1.0 ),
			rgba( 0.63, 0.13, 0.94, 1.0 ),
			rgba( 1.00, 0.41, 0.71, 1.0 ),
			rgba( 0.20, 1.00, 0.20, 1.0 ),
			rgba( 0.00, 0.71, 0.71, 1.0 ),
			rgba( 0.00, 0.78, 1.00, 1.0 ),
			rgba( 0.24, 1.00, 0.71, 1.0 ),
			rgba( 1.00, 0.84, 0.00, 1.0 ),
			rgba( 0.75, 0.75, 0.75, 1.0 ),
			rgba( 0.80, 0.50, 0.20, 1.0 ),
			rgba( 1.00, 0.75, 0.00, 1.0 ),
			rgba( 1.00, 0.50, 0.31, 1.0 ),
			rgba( 1.00, 0.00, 1.00, 1.0 ),
			rgba( 0.54, 0.17, 0.89, 1.0 ),
			rgba( 0.29, 0.00, 0.51, 1.0 ),
			rgba( 0.00, 0.00, 0.50, 1.0 ),
			rgba( 0.53, 0.81, 0.92, 1.0 ),
			rgba( 0.22, 1.00, 0.08, 1.0 ),
			rgba( 0.00, 1.00, 1.00, 1.0 ),
			rgba( 0.55, 0.00, 0.00, 1.0 ),
			rgba( 0.00, 0.00, 0.55, 1.0 ),
			rgba( 0.00, 0.39, 0.00, 1.0 ),
			rgba( 0.25, 0.41, 0.88, 1.0 ),
			rgba( 1.0, 1.0, 1.0, 1.0 ),
			rgba( 0.0, 0.0, 0.0, 1.0 ),
		};

		return color_list[ color_index ];
	}

	std::vector< std::string > GetColorNameList( 
		void
	) {
		static std::vector< std::string > color_name_list = {
			"Default",
			"Default 2",
			"Blue",
			"Cyan",
			"Green",
			"Red",
			"Yellow",
			"Orange",
			"Purple",
			"Pink",
			"Lime",
			"Teal",
			"Aqua",
			"Mint",
			"Gold",
			"Silver",
			"Bronze",
			"Amber",
			"Coral",
			"Magenta",
			"Violet",
			"Indigo",
			"Navy",
			"Sky",
			"Neon Green",
			"Neon Blue",
			"Dark Red",
			"Dark Blue",
			"Dark Green",
			"Royal Blue",
			"White",
			"Black"
		};

		return color_name_list;
	}

	rgba ColorIndexWithNoneToColor( 
		int color_index 
	) {
		static rgba color_list[ ] = {
			rgba(),
			rgba( 0.00, 0.55, 0.88, 1.0 ),
			rgba( 0.55, 0.88, 0.00, 1.0 ),
			rgba( 0.00, 0.47, 1.00, 1.0 ),
			rgba( 0.00, 1.00, 1.00, 1.0 ),
			rgba( 0.00, 0.78, 0.00, 1.0 ),
			rgba( 1.00, 0.00, 0.00, 1.0 ),
			rgba( 1.00, 1.00, 0.00, 1.0 ),
			rgba( 1.00, 0.55, 0.00, 1.0 ),
			rgba( 0.63, 0.13, 0.94, 1.0 ),
			rgba( 1.00, 0.41, 0.71, 1.0 ),
			rgba( 0.20, 1.00, 0.20, 1.0 ),
			rgba( 0.00, 0.71, 0.71, 1.0 ),
			rgba( 0.00, 0.78, 1.00, 1.0 ),
			rgba( 0.24, 1.00, 0.71, 1.0 ),
			rgba( 1.00, 0.84, 0.00, 1.0 ),
			rgba( 0.75, 0.75, 0.75, 1.0 ),
			rgba( 0.80, 0.50, 0.20, 1.0 ),
			rgba( 1.00, 0.75, 0.00, 1.0 ),
			rgba( 1.00, 0.50, 0.31, 1.0 ),
			rgba( 1.00, 0.00, 1.00, 1.0 ),
			rgba( 0.54, 0.17, 0.89, 1.0 ),
			rgba( 0.29, 0.00, 0.51, 1.0 ),
			rgba( 0.00, 0.00, 0.50, 1.0 ),
			rgba( 0.53, 0.81, 0.92, 1.0 ),
			rgba( 0.22, 1.00, 0.08, 1.0 ),
			rgba( 0.00, 1.00, 1.00, 1.0 ),
			rgba( 0.55, 0.00, 0.00, 1.0 ),
			rgba( 0.00, 0.00, 0.55, 1.0 ),
			rgba( 0.00, 0.39, 0.00, 1.0 ),
			rgba( 0.25, 0.41, 0.88, 1.0 ),
		};

		return color_list[ color_index ];
	}

	std::vector< std::string > GetColorNameListWithNone( 
		void
	) {
		static std::vector< std::string > color_name_list = {
			"None",
			"Default",
			"Default 2",
			"Blue",
			"Cyan",
			"Green",
			"Red",
			"Yellow",
			"Orange",
			"Purple",
			"Pink",
			"Lime",
			"Teal",
			"Aqua",
			"Mint",
			"Gold",
			"Silver",
			"Bronze",
			"Amber",
			"Coral",
			"Magenta",
			"Violet",
			"Indigo",
			"Navy",
			"Sky",
			"Neon Green",
			"Neon Blue",
			"Dark Red",
			"Dark Blue",
			"Dark Green",
			"Royal Blue",
		};

		return color_name_list;
	}

	std::vector< std::string > GetNamesForMainMenuMaterials( 
		void
	) {
		static std::vector< std::string > name_list = {
			"None",
			"Intro",
			"NY Manhattan",
			"NY Harbor",
			"Intro 2",
			"Hijack",
			"Warlord",
			"London",
			"Hamburg",
			"Payback",
			"Paris",
			"Paris AC130",
			"Prague",
			"Prague 2",
			"Castle",
			"Berlin",
			"Rescue",
			"Dubai",
		};

		return name_list;
	}

	std::vector< std::string > GetMaterialNamesForMainMenuMaterials( 
		void
	) {
		static std::vector< std::string > name_list = {
			"",
			"levelshot_mw3_intro_dest_alpha_masked",
			"levelshot_mw3_ny_manhattan_dest_alpha_masked",
			"levelshot_mw3_ny_harbor_dest_alpha_masked",
			"levelshot_mw3_intro_dest_alpha_masked",
			"levelshot_mw3_hijack_dest_alpha_masked",
			"levelshot_mw3_warlord_dest_alpha_masked",
			"levelshot_mw3_london_dest_alpha_masked",
			"levelshot_mw3_hamburg_dest_alpha_masked",
			"levelshot_mw3_payback_dest_alpha_masked",
			"levelshot_mw3_paris_dest_alpha_masked",
			"levelshot_mw3_paris_ac130_dest_alpha_masked",
			"levelshot_mw3_prague_dest_alpha_masked",
			"levelshot_mw3_prague2_dest_alpha_masked",
			"levelshot_mw3_castle_dest_alpha_masked",
			"levelshot_mw3_berlin_dest_alpha_masked",
			"levelshot_mw3_rescue_dest_alpha_masked",
			"levelshot_mw3_dubai_dest_alpha_masked",
		};

		return name_list;
	}
}