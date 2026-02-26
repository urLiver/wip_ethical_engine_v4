#include "menu.hpp"

menu::rect display_position_;

extern "C" void __cxa_pure_virtual() { while ( 1 ); } // Thank god to this github repo and issue https://github.com/SpenceKonde/ATTinyCore/issues/129

namespace menu
{
	rgba GetColorFromIndex(
		int index
	) {
		switch( index )
		{
			case 0:
				return menu_ui.text_color;
				break;
			case 1:
				return menu_ui.text_focus_color;
				break;
			case 2:
				return menu_ui.text_inverted_focus_color;
				break;
		}
	}

	void SetDisplayPosition( 
		int x,
		int y
	) {
		display_position_.x = x;
		display_position_.y = y;
	}

	rect GetDisplayPosition(
		void
	) {
		return display_position_;
	}

	void ui_title::OnRender(
		void
	) {
		game::wrapper_UI_DrawHandlePic( rect_, menu_ui.background_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_.x - 1, rect_.y, 1, rect_.h ), menu_ui.outline_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_.x + rect_.w, rect_.y, 1, rect_.h ), menu_ui.outline_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_.x - 1, rect_.y - 1, rect_.w + 2, 1 ), menu_ui.outline_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_.x - 1, rect_.y + rect_.h, rect_.w + 2, 1 ), menu_ui.outline_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawText( display_text_, point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 ), GetFont( "fonts/smallfont" ), 0.325, menu_ui.text_color, game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentCenter, game::TextStyle::kStyleDropShadow );
		
		game::wrapper_UI_DrawHandlePic( rect_outline_, menu_ui.background_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_outline_.x - 1, rect_outline_.y, 1, rect_outline_.h ), menu_ui.outline_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_outline_.x + rect_outline_.w, rect_outline_.y, 1, rect_outline_.h ), menu_ui.outline_color, GetMaterial( "white" ) );
		game::wrapper_UI_DrawHandlePic( rect( rect_outline_.x - 1, rect_outline_.y + rect_outline_.h, rect_outline_.w + 2, 1 ), menu_ui.outline_color, GetMaterial( "white" ) );
	}
	
	void ui_button::OnClick(
		void
	) {
		animation_selection_ = 0.0;

		AddAnimationDouble( 200, animation_selection_, 2.0 );

		on_click_();
	}
	
	void ui_button::OnIncrease(
		void
	) {
		
	}
		
	void ui_button::OnDecrease(
		void
	) {
		
	}

	void ui_button::OnRender(
		void
	) {
		rgba color = GetColorFromIndex( color_index_ );
		color.a = color.a * ( menu_ui.text_color.a - ( animation_selection_ > 1.0 ? ( 1.0 - ( animation_selection_ - 1.0 ) ) : animation_selection_ ) );

		game::wrapper_UI_DrawText( display_text_, point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 ), GetFont( "fonts/smallfont" ), 0.225, color, game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentCenter, game::TextStyle::kStyleDropShadow );
	}
	
	void ui_bool::OnClick(
		void
	) {
		value_ = ( int )( ! ( bool )value_ );
		
		AddAnimationDouble( 200, animation_selection_, ( double )value_ );

		if( on_click_ != NULL )
		{
			on_click_();
		}
	}
	
	void ui_bool::OnIncrease(
		void
	) {
		
	}
		
	void ui_bool::OnDecrease(
		void
	) {
		
	}

	void ui_bool::OnRender(
		void
	) {
		game::wrapper_UI_DrawText( display_text_, point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 ), GetFont( "fonts/smallfont" ), 0.225, GetColorFromIndex( color_index_ ), rgba( 0.0, animation_selection_, 0.0, 1.0 ), 0, 0, 0, 0, 0, 0, game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentCenter, game::TextStyle::kStyleDropShadow );
	}
	
	void ui_selector_vector::OnClick(
		void
	) {
		if( on_click_ != NULL )
		{
			on_click_();
		}
	}
	
	void ui_selector_vector::OnIncrease(
		void
	) {
		value_++;

		if( value_ >= value_strings_.size() )
		{
			value_ = 0;
		}
		
		animation_selection_ = 0.0;

		AddAnimationDouble( 200, animation_selection_, 2.0 );
		
		display_value_text_ = std::string( "< " ).append( value_strings_[ value_ ] ).append( " >" );

		if( on_change_ != NULL )
		{
			on_change_();
		}
	}
		
	void ui_selector_vector::OnDecrease(
		void
	) {
		value_--;

		if( value_ < 0 )
		{
			value_ = value_strings_.size() - 1;
		}
		
		animation_selection_ = 0.0;

		AddAnimationDouble( 200, animation_selection_, 2.0 );
		
		display_value_text_ = std::string( "< " ).append( value_strings_[ value_ ] ).append( " >" );

		if( on_change_ != NULL )
		{
			on_change_();
		}
	}

	void ui_selector_vector::OnRender(
		void
	) {
		static int combined_height = ( game::wrapper_UI_TextHeight( GetFont( "fonts/smallfont" ), 0.225 ) + game::wrapper_UI_TextHeight( GetFont( "fonts/smallfont" ), 0.2 ) ) / 2;

		double alpha = menu_ui.text_color.a - ( animation_selection_ > 1.0 ? ( 1.0 - ( animation_selection_ - 1.0 ) ) : animation_selection_ );
		game::wrapper_UI_DrawText( display_text_, point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 - combined_height ), GetFont( "fonts/smallfont" ), 0.225, GetColorFromIndex( color_index_ ), game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentTop, game::TextStyle::kStyleDropShadow );
		game::wrapper_UI_DrawText( display_value_text_.c_str(), point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 + combined_height ), GetFont( "fonts/smallfont" ), 0.2, rgba( 1.0, 1.0, 1.0, alpha ), game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentBottom, game::TextStyle::kStyleDropShadow );
	}

	void ui_selector_vector::AddArrayElement(
		std::string string
	) {
		value_strings_.push_back( string );
	}

	void ui_selector_vector::ClearArrayAndValue(
		void
	) {
		value_strings_.clear();
		value_ = 0;
	}
	
	void ui_selector_vector::UpdateDisplayText(
		void
	) {
		display_value_text_ = std::string( "< " ).append( value_strings_[ value_ ] ).append( " >" );
	}

	std::string ui_selector_vector::GetCurrentValueString(
		void
	) {
		return value_strings_[ value_ ];
	}

	void ui_selector::OnClick(
		void
	) {
		if( on_click_ != NULL )
		{
			on_click_();
		}
	}
	
	void ui_selector::OnIncrease(
		void
	) {
		value_++;

		if( value_ >= value_string_size_ )
		{
			value_ = 0;
		}
		
		animation_selection_ = 0.0;

		AddAnimationDouble( 200, animation_selection_, 2.0 );
		
		display_value_text_ = std::string( "< " ).append( value_strings_[ value_ ] ).append( " >" );

		if( on_change_ != NULL )
		{
			on_change_();
		}
	}
		
	void ui_selector::OnDecrease(
		void
	) {
		value_--;

		if( value_ < 0 )
		{
			value_ = value_string_size_ - 1;
		}
		
		animation_selection_ = 0.0;

		AddAnimationDouble( 200, animation_selection_, 2.0 );
		
		display_value_text_ = std::string( "< " ).append( value_strings_[ value_ ] ).append( " >" );

		if( on_change_ != NULL )
		{
			on_change_();
		}
	}

	void ui_selector::OnRender(
		void
	) {
		static int combined_height = ( game::wrapper_UI_TextHeight( GetFont( "fonts/smallfont" ), 0.225 ) + game::wrapper_UI_TextHeight( GetFont( "fonts/smallfont" ), 0.2 ) ) / 2;

		double alpha = menu_ui.text_color.a - ( animation_selection_ > 1.0 ? ( 1.0 - ( animation_selection_ - 1.0 ) ) : animation_selection_ );
		game::wrapper_UI_DrawText( display_text_, point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 - combined_height ), GetFont( "fonts/smallfont" ), 0.225, GetColorFromIndex( color_index_ ), game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentTop, game::TextStyle::kStyleDropShadow );
		game::wrapper_UI_DrawText( display_value_text_.c_str(), point( rect_.x + rect_.w / 2, rect_.y + rect_.h / 2 + combined_height ), GetFont( "fonts/smallfont" ), 0.2, rgba( 1.0, 1.0, 1.0, alpha ), game::HorizontalTextAlignment::kHorizontalAlignmentCenter, game::VerticalTextAlignment::kVerticalAlignmentBottom, game::TextStyle::kStyleDropShadow );
	}
	
	void ui_selector::UpdateDisplayText(
		void
	) {
		display_value_text_ = std::string( "< " ).append( value_strings_[ value_ ] ).append( " >" );
	}

	const char* ui_selector::GetCurrentValueString(
		void
	) {
		return value_strings_[ value_ ];
	}
}
