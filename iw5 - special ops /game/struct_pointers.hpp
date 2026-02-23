#pragma once

#include "game.hpp"

#define WEAK __declspec( selectany )

namespace game
{
    WEAK WeaponDef** bg_weaponDefs = reinterpret_cast< WeaponDef** >( 0x1EC8D44 );
    WEAK WeaponCompleteDef** bg_weaponCompleteDefs = reinterpret_cast< WeaponCompleteDef** >( 0x1EC8984 );
}
