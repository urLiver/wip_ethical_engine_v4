#pragma once

#include "game.hpp"

#define WEAK __declspec( selectany )

/*
	Important:
	
	Functions ending on _Fucked dont follow the standard naming to make them stand 
	out as those are function not using the game types as params, 
	due to something causing crashes when using the standard types 
	and calling them in the same way
*/

namespace game
{
	WEAK libpsutil::symbol< int ( LocalClientNum_t localClientNum )> CL_GetCurrentCmdNumber{ 0x7452C };
	WEAK libpsutil::symbol< bool ( LocalClientNum_t localClientNum )> CL_IsLocalClientInGame{ 0x81658 };
	WEAK libpsutil::symbol< int ( LocalClientNum_t localClientNum )> CG_GetClientNumForLocal{ 0x3619C };
	WEAK libpsutil::symbol<int()> Sys_Milliseconds{ 0x1E339C };
	WEAK libpsutil::symbol< int ( const char* text, int maxChars, Font_s* font, double scale ) > UI_TextWidth{ 0x24E8B8 };
	WEAK libpsutil::symbol< int ( Font_s* font, double scale ) > UI_TextHeight{ 0x24E968 };
	WEAK libpsutil::symbol< Material* ( const char *name, int imageTrack ) > Material_RegisterHandle{ 0x3538CC };
	WEAK libpsutil::symbol< Font_s* ( const char *name, int imageTrack ) > R_RegisterFont{ 0x349158 };
	WEAK libpsutil::symbol< const char * ( const char *text, int bufferSize, int pixelsAvailable, Font_s *font, double scale ) > R_TextLineWrapPositionModCase{ 0x349468 };
	WEAK libpsutil::symbol< void ( ScreenPlacement* scrPlace, const char* text, rectDef_s* rect, Font_s* font, double x, double y, double scale, const float* color, int style, int textAlignMode, rectDef_s* textRect, bool clipTextToRec ) > UI_DrawWrappedText{ 0x25C580 };
	WEAK libpsutil::symbol< void ( ScreenPlacement* scrPlace, const char* text, int maxChars, Font_s* font, double x, double y, int horzAlign, int vertAlign, double scale, const float* color, int style ) > UI_DrawText{ 0x24F030 };
	WEAK libpsutil::symbol< void ( ScreenPlacement* scrPlace, const char* text, int maxChars, Font_s* font, double x, double y, int horzAlign, int vertAlign, double scale, const float* color, int style, const float* glowColor, bool subtitle, bool cinematic, Material* fxMaterial, Material* fxMaterialGlow, int fxBirthTime, int fxLetterTime, int fxDecayStartTime, int fxDecayDuration ) > UI_DrawTextWithGlow{ 0x24F168 };
	WEAK libpsutil::symbol< void ( ScreenPlacement* scrPlace, double x, double y, double w, double h, int horzAlign, int vertAlign, const float* color, Material* material ) > UI_DrawHandlePic{ 0x23B550 };
	WEAK libpsutil::symbol< void ( ScreenPlacement *scrPlace, double x, double y, double w, double h, int horzAlign, int vertAlign, double s1, double t1, double s2, double t2, const float *color, Material *material ) > CL_DrawStretchPic{ 0x74E50 };
	WEAK libpsutil::symbol< void ( ScreenPlacement *scrPlace, int x, int y, int w, int h, int horzAlign, int vertAlign ) > UI_SetScissorRect{ 0x24E0F0 };
	WEAK libpsutil::symbol< void () > UI_ClearScissorRect{ 0x24E1D4 };
	WEAK libpsutil::symbol< ScreenPlacement* ( LocalClientNum_t localClientNum ) > ScrPlace_GetActivePlacement{ 0x96BB4 };
	WEAK libpsutil::symbol< int ( gentity_s*, Weapon, weaponParms* ) > Weapon_GrenadeLauncher_Fire{ 0x18D4E8 };
	WEAK libpsutil::symbol< gentity_s* ( gentity_s *ent, Weapon *weapon, double spread, weaponParms *wp, const float *gunVel, missileFireParms *fireParms, bool magicBullet ) > Weapon_RocketLauncher_Fire{ 0x18D930 };
	WEAK libpsutil::symbol< int ( gentity_s *parent, Weapon *weapon, float *start, float *dir, const float *gunVel, missileFireParms *fireParms, bool magicBullet ) > G_FireRocket{ 0x157C08 };
    WEAK libpsutil::symbol< Weapon*( Weapon*, const char* name ) > G_GetWeaponForName{ 0x18E82C };
	WEAK libpsutil::symbol< int () > BG_GetNumWeapons{ 0x2BBB7C };
    WEAK libpsutil::symbol< unsigned int ( const char *str, unsigned int user ) > SL_GetString{ 0x229078 };
	WEAK libpsutil::symbol< int ( playerState_s *ps, const int gametime ) > PM_GetSprintLeft{ 0x2A4350 };
	WEAK libpsutil::symbol< int ( playerState_s *ps ) > BG_GetMaxSprintTime{ 0x2A2EC8 };
	WEAK libpsutil::symbol< gentity_s* ( gentity_s *ent, weaponParms *wp ) > Weapon_Throw_Grenade{ 0x18D238 };
    WEAK libpsutil::symbol< void ( playerState_s* ent, Weapon weapon, int altModelIndex ) > G_GivePlayerWeapon{ 0x18E3BC };
    WEAK libpsutil::symbol< int ( LocalClientNum_t localClientNum, float *point, double padLeft, double padRight, double padTop, double padBottom, float *resultNormal, float *resultDist ) > ClampScreenPosToEdges{ 0x2FA90 };
    WEAK libpsutil::symbol< int ( LocalClientNum_t localClientNum, ScreenPlacement *scrPlace, const float *worldPos, float *outScreenPos ) > CG_WorldPosToScreenPosReal{ 0x27660 };
    WEAK libpsutil::symbol< double ( double v, double u ) > atan2{ 0x444E28 };
    WEAK libpsutil::symbol< void ( double x, double y, double w, double h, double s1, double t1, double s2, double t2, __int64 a9, float* color, Material* material, double angle ) > CL_DrawStretchPicPhysicalRotateXY{ 0x75078 };

	
	WEAK libpsutil::symbol< __int64 ( unsigned int*, const char* ) > GetWeaponIndexForName_Fucked{ 0x18E82C };
	WEAK libpsutil::symbol< __int64 ( __int64 a1, __int64 a2, unsigned int a3 ) > G_GivePlayerWeapon_Fucked{ 0x18E3BC };
	WEAK libpsutil::symbol< __int64 ( __int64 a1, unsigned int a2, unsigned int a3, __int64 a4, int a5 ) > AddAmmo_Fucked{ 0x145B34 };
	WEAK libpsutil::symbol< __int64 ( __int64 a1, int a2, unsigned int a3 ) > G_GetNeededStartAmmo_Fucked{ 0x133FCC };
}
// Actor_FirstActor uses a team_t
// 