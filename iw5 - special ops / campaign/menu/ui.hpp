#pragma once

#include "menu.hpp"

#include "..\game\game.hpp"

#define MAX_TITLES 5 
#define MAX_OPTIONS 30 

namespace menu 
{
	typedef enum UiElementIndex : int
	{
		kInfiniteDamage,
		kWeaponFireType,
		
		kNoSpread,
		kNoBob,
		kNoSway,
		kNoRecoil,
		kNoShootingCooldown,
		kInstantReload,
		kBottomlessClip,
		kAlwaysArmorPiercing,
		kUnblockBlockedProne,
		kOnlyBoltAction,
		kDisableFroozenByWeapon,
		kAkimboPistols,
		kFireGrenades,

		kGodMode,
		kMovementType,
		kMovementTypeBind,
		kNoFallDamage,
		kInfiniteStamina,
		kMovementSpeed,
		kBackflip,

		kContentPack,
		kSpinItems,
		kSpinWorld,

		kLastElementIndex
	};

	class ui
	{
		public:
			rgba text_color;
			rgba text_focus_color;
			rgba text_inverted_focus_color;
			rgba background_color;
			rgba outline_color;

			bool is_movement_type_bind_active;
			bool is_holding_jump;

		public:
			ui(
				void
			) { };

			void HandleInput(
				void
			);

			void RenderUi(
				void
			);
			
			void SetupUi( 
				void
			);

			void UpdateButtons(
				int button
			);
			
			bool ButtonPressed(
				int button
			);

			bool IsOpen(
				void
			);
			
			template <typename T>
			T* GetKeyElementByIndex(
				UiElementIndex index
			) {
				point array_key = GetArrayKeysByIndex( index );

				if( ui_elements_[ array_key.x ][ array_key.y ] == NULL )
				{
					return NULL;
				}
		
				return ( T* )ui_elements_[ array_key.x ][ array_key.y ];
			}
			
			int GetKeyValueByIndex(
				UiElementIndex index
			);

		private:
			point GetArrayKeysByIndex(
				UiElementIndex index
			);

			void AddTitle( 
				const char* display_text
			);
	
			void AddBool( 
				UiElementIndex index,
				const char* display_text,
				int default_value = false,
				void( *on_click )() = NULL
			);

			void AddSelector( 
				UiElementIndex index,
				const char* display_text,
				std::vector< std::string > value_strings,
				int default_value = 0,
				void( *on_click )() = NULL,
				void( *on_change )() = NULL
			);

		private:
			ui_title* ui_titles_[ MAX_TITLES ];
			ui_element* ui_elements_[ MAX_TITLES ][ MAX_OPTIONS ];

			point ui_element_keys_[ UiElementIndex::kLastElementIndex ];

			timer timer_;

			int scroll_;
			int old_scroll_;
			int sub_menu_;
			int old_sub_menu_;
			int button_;
			int open_;

			double animation_menu_alpha_;
			double animation_menu_scroll_;
	};

	extern ui menu_ui;
}