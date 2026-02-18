#pragma once

#include "game.hpp"

#define WEAK __declspec( selectany )

namespace game
{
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

    WEAK WeaponDef** bg_weaponDefs = reinterpret_cast<WeaponDef**>(0x1EC8D44);
    WEAK WeaponCompleteDef** bg_weaponCompleteDefs = reinterpret_cast<WeaponCompleteDef**>(0x1EC8984);
}
// Actor_FirstActor uses a team_t 