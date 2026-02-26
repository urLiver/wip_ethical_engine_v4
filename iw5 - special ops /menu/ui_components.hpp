#pragma once

#include "menu.hpp"

#include <libpsutil.h>

namespace menu
{
	void SetDisplayPosition( 
		int x,
		int y
	);

	rect GetDisplayPosition(
		void
	);

	class ui_title
	{
		public:
			ui_title( 
				const char* display_text
			): display_text_( display_text ), rect_( GetDisplayPosition().x, GetDisplayPosition().y, 100.0, 18.0 ), rect_outline_( GetDisplayPosition().x + 6.0, GetDisplayPosition().y + 19.0, 88.0, 0 ) { 
				SetDisplayPosition( rect_.x + 6.0, rect_outline_.y );
			};

			void SetOptionRectHeight( 
				int h
			) {
				rect_outline_.h = h;
			}

			rect GetRectOutline(
				void
			) {
				return rect_outline_;
			}

			void OnRender(
				void
			);

		private:
			const char* display_text_;

			rect rect_;
			rect rect_outline_;
	};

	class ui_element 
	{
		public:
			virtual ~ui_element() {}

			ui_element(
				void
			) {
			
			};

			ui_element( 
				const char* display_text,
				int value,
				void( *on_click )(),
				void( *on_change )()
			): display_text_( display_text ), value_( value ), rect_( GetDisplayPosition() ), on_click_( on_click ), on_change_( on_change ), color_index_( 0 ), animation_selection_( 0 ) { };

			virtual void OnClick(
				void
			) = 0;
	
			virtual void OnIncrease(
				void
			) = 0;
		
			virtual void OnDecrease(
				void
			) = 0;

			virtual void OnRender(
				void
			) = 0;

			rect& GetRect(
				void 
			) {
				return rect_;
			}

			void UpdateColorIndex( 
				int index
			) {
				color_index_ = index;
			}

			int GetValue(
				void
			) {
				return value_;
			}

		protected:
			int value_;
			int color_index_;

			const char* display_text_;

			rect rect_;

			double animation_selection_;
			
			void( *on_change_ )();
			void( *on_click_ )();
	};

	class ui_button : public ui_element
	{
		public:
			ui_button( 
				const char* display_text,
				void( *on_click )()
			): ui_element( display_text, 0, on_click, NULL ) { 
				rect_.h = 16.0;
				rect_.w = 88.0;
				
				SetDisplayPosition( rect_.x, rect_.y + rect_.h );
			};

			void OnClick(
				void
			) override;
	
			void OnIncrease(
				void
			) override;
		
			void OnDecrease(
				void
			) override;

			void OnRender(
				void
			) override;
	};

	class ui_bool : public ui_element
	{
		public:
			ui_bool( 
				const char* display_text,
				bool default_value,
				void( *on_click )() = NULL
			): ui_element( display_text, default_value, on_click, NULL ) { 
				rect_.h = 16.0;
				rect_.w = 88.0;
				animation_selection_ = ( double )default_value;
				
				SetDisplayPosition( rect_.x, rect_.y + rect_.h );
			};

			void OnClick(
				void
			) override;
	
			void OnIncrease(
				void
			) override;
		
			void OnDecrease(
				void
			) override;

			void OnRender(
				void
			) override;
	};
	
	class ui_selector : public ui_element
	{
		public:
			ui_selector( 
				const char* display_text,
				int default_value,
				const char** value_strings,
				size_t value_string_size,
				void( *on_click )() = NULL,
				void( *on_change )() = NULL
			): ui_element( display_text, default_value, on_click, on_change ), value_strings_( value_strings ), value_string_size_( value_string_size ) {
				rect_.h = 26.0;
				rect_.w = 88.0;

				display_value_text_ = std::string( "< " ).append( value_strings[ default_value ] ).append( " >" );

				SetDisplayPosition( rect_.x, rect_.y + rect_.h );
			};

			void OnClick(
				void
			) override;
	
			void OnIncrease(
				void
			) override;
		
			void OnDecrease(
				void
			) override;

			void OnRender(
				void
			) override;

			void UpdateDisplayText(
				void
			);

			const char* GetCurrentValueString(
				void
			);

		private:
			std::string display_value_text_;

			const char** value_strings_;

			size_t value_string_size_;
	};

	class ui_selector_vector : public ui_element
	{
		public:
			ui_selector_vector( 
				const char* display_text,
				int default_value,
				std::vector< std::string > value_strings,
				void( *on_click )() = NULL,
				void( *on_change )() = NULL
			): ui_element( display_text, default_value, on_click, on_change ), value_strings_( value_strings ) {
				rect_.h = 26.0;
				rect_.w = 88.0;

				display_value_text_ = std::string( "< " ).append( value_strings[ default_value ] ).append( " >" );

				SetDisplayPosition( rect_.x, rect_.y + rect_.h );
			};

			void OnClick(
				void
			) override;
	
			void OnIncrease(
				void
			) override;
		
			void OnDecrease(
				void
			) override;

			void OnRender(
				void
			) override;

			void AddArrayElement(
				std::string string
			);

			void ClearArrayAndValue(
				void
			);
			
			void UpdateDisplayText(
				void
			);

			std::string GetCurrentValueString(
				void
			);

		private:
			std::string display_value_text_;

			std::vector< std::string > value_strings_;
	};
}
