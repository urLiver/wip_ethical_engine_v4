#include "menu.hpp"

#include <math.h>

namespace menu
{
    void DrawOffScreenPointer(
        const float *world_position,
        rgba color,
        game::Material* material = GetMaterial( "objective_onscreen_arrow" ),
        double offset_x = 200.0,
        double offset_y = 200.0,
        double arrow_width = 25.0,
        double arrow_height = 25.0
    ) {
        float screen_position[ 2 ];
        float clamp_normal[ 2 ];
        float clamp_distance;

        game::CG_WorldPosToScreenPosReal( game::LOCAL_CLIENT_0, game::ScrPlace_GetActivePlacement( game::LOCAL_CLIENT_0 ), world_position, screen_position );
        
        bool clamped = game::ClampScreenPosToEdges( game::LOCAL_CLIENT_0, screen_position, offset_x, offset_y, offset_x, offset_y, clamp_normal, &clamp_distance );
        
        if ( clamped && clamp_distance > 0.0f )
        {
            float rotationDeg = game::atan2( clamp_normal[ 0 ], -clamp_normal[ 1 ] ) * 57.295776f;
            
            game::CL_DrawStretchPicPhysicalRotateXY( screen_position[ 0 ] - arrow_width * 0.5f, screen_position[ 1 ] - arrow_height * 0.5f, arrow_width, arrow_height, 0.0f, 0.0f, 1.0f, 1.0f, NULL, ( float* )&color, material, rotationDeg );
        }
    }

    void RenderEsp(
        void
    ) {
        float worldpos[ 3 ] = { 0, 0, 0 };
        DrawOffScreenPointer( worldpos, rgba( 1, 0, 0, 1 ) );
    }
    
    void RenderCustomRadar(
        void
    ) {
    
    }

    void RenderHud(
        void
    ) {
        RenderCustomRadar();

        // Information on the top right same as aw
    }

    void RenderVisuals(
        void
    ) {
        if( ! game::CL_IsLocalClientInGame( game::LOCAL_CLIENT_0 ) )
        {
            return;
        }

        RenderEsp();

        RenderHud();
    }
}