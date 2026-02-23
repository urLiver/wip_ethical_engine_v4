#pragma once

#include "game.hpp"

#include "..\utils\utils.hpp"

#define WEAK __declspec( selectany )

namespace game
{
    // using dvar_t_unfilled as the dvar_t iw5sp.exe.idb has its current dvar value at a different memory offset
    WEAK utils::table< dvar_t_unfilled* > dvar_table;
}
