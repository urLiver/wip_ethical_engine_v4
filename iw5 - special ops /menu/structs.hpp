#pragma once

#include "menu.hpp"

#include <libpsutil.h>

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
		kGiveWeapon,
		
		kFieldOfView,
		kLeftHand,

		kGodMode,
		kMovementType,
		kMovementTypeBind,
		kNoFallDamage,
		kInfiniteStamina,
		kMovementSpeed,
		kBackflip,
		kDoubleThrownGrenades,

		kContentPack,
		kSpinItems,
		kSpinWorld,
		kDontUseCash,
		kSpoofCamo,
		kUncapFps,
		kImproveFps,
		kMissileMacross,
		kDisableActorThinking,
		kDisableActorSpawning,

		kMenuTheme,
		kEspVisibile,
		kEspInvisibile,
		kEspDowned,
		kEspItems,
		kCustomMw3MainMenu,
		kMainMenuColor,
		kMainMenuImage,
		kMainMenuAnimation,
		kMainMenuRemoveSmoke,

		kLastElementIndex
	};

	struct rect
	{
		public:
			int x;
			int y;
			int w;
			int h;

			rect(
				void 
			) { };

			rect( 
				int x, 
				int y, 
				int w,
				int h 
			): x( x ), y( y ), w( w ), h( h ) { };
	};
	
	struct point
	{
		public:
			int x;
			int y;

			point(
				void 
			) { };

			point( 
				int x, 
				int y
			): x( x ), y( y ) { };
	};

	struct rgba
	{
		public:
			float r;
			float g;
			float b;
			float a;
			
			rgba( 
				float r = 0.0, 
				float g = 0.0, 
				float b = 0.0,
				float a = 0.0 
			): r( r ), g( g ), b( b ), a( a ) { };
	};

	struct timer
	{
		private:
			int time_;
			int delay_;

		public:
			bool Ready( 
				void
			);

			void Wait( 
				int milliseconds
			);
	};

	struct animation_double
	{
		int end_time;
		int time;
		double* from;
		double to;
		double difference;
	};
	
	void AddAnimationDouble( 
		int milliseconds, 
		double& from,
		double to 
	);
	
	void DoubleAnimationsAnimate(
		void
	);

	extern 	std::vector< animation_double > animation_double_list;
}
