#include "menu.hpp"

#include "..\game\game.hpp"

namespace menu 
{
	std::vector< animation_double > animation_double_list;

	bool timer::Ready(
		void 
	) {
		return ( ( game::Sys_Milliseconds() - time_ ) >= delay_ );
	}
	
	void timer::Wait( 
		int milliseconds
	) {
		time_ = game::Sys_Milliseconds();
		delay_ = milliseconds;
	}

	void AddAnimationDouble( 
		int milliseconds, 
		double& from,
		double to 
	) {
		animation_double animation;
		animation.end_time = game::Sys_Milliseconds() + milliseconds;
		animation.time = milliseconds;
		animation.from = &from;
		animation.difference = to - from;
		animation.to = to;

		animation_double_list.add( animation );
	}

	void DoubleAnimationsAnimate(
		void
	) {
		int current_time = game::Sys_Milliseconds();

		for ( auto it = animation_double_list.begin(); it != animation_double_list.end(); )
		{
			if ( it->end_time <= current_time )
			{
				*it->from = it->to;
				it = animation_double_list.erase( it );

				continue;
			}

			*it->from = ( it->to - it->difference * ( double )MATH_CLAMP( ( ( double )it->end_time - ( double )current_time ) / ( double )it->time, 0.0, 1.0 ) );

			++it;
		}
	}
}