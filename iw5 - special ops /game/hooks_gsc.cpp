#include "game.hpp"

#include "..\menu\menu.hpp"

/*
	Important:
	
	functions and detours dont follow standart naming to make them standout against there normal functions in symbol.hpp and also to make it easier to find out which is which for the hook placing
*/

/*
    File Contains hooks used for / in or related to the GSC, so we keep hook.cpp a bit more clean
*/

namespace game 
{
	detour* detour_StringTable_Lookup;
	char * hook_StringTable_Lookup(
		StringTable *table, 
		const int comparisonColumn, 
		const char *value, 
		const int valueColumn
	) {
		if( table != NULL && table->name != NULL && ! strcmp( table->name, "sp/survival_armories.csv" ) && comparisonColumn == 1 && valueColumn == 3 && menu::menu_ui.GetKeyValueByIndex( menu::UiElementIndex::kDontUseCash ) )
		{
			return "0";
		}
		
		return detour_StringTable_Lookup->invoke< char* >( table, comparisonColumn, value, valueColumn );
	}
	
	void InitializeGscRelatedHooks(
		void
	) {
		detour_StringTable_Lookup = new detour( static_cast< int >( 0x276A98 ), hook_StringTable_Lookup );
	}
	
	void DestroyGscRelatedHooks(
		void 
	) {
		detour_StringTable_Lookup->~detour();
	}
}
