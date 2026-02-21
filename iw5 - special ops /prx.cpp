/*
 * File: prx.cpp
 * -------------------
 * Entrypoint to this whole sprx, where we start a thread to wait and then
 * init all the modules, which will hook game functions around the time the game is loade
 * and if the sprx gets unloaded each module will unhook the function it hooked
 */

#include <stdlib.h>
#include <sys\prx.h>
#include <sys\ppu_thread.h>
#include <sys\Timer.h>

#include <libpsutil.h>

#include "game\game.hpp"
#include "menu\menu.hpp"

SYS_MODULE_INFO( EthicalEngine, 0, 1, 1 );
SYS_MODULE_START( prx_entry );
SYS_MODULE_STOP( prx_stop );

extern "C" int prx_entry(
	void
) {
	sys_ppu_thread_t ID;
	
	sys_ppu_thread_create( &ID, []( uint64_t ) 
	{
		sys_timer_usleep( 10000000 );
	
		menu::menu_ui = menu::ui();

		menu::menu_ui.SetupUi();

		game::InitializeHooks();

		game::InitializeGscRelatedHooks();

		sys_ppu_thread_exit( 0 );

	}, NULL, 0x7FC, 0x100, 0, "InitializeThread" );

	return SYS_PRX_RESIDENT;
}

extern "C" int prx_stop( 
	void
) {
	game::DestroyHooks();

	game::DestroyGscRelatedHooks();

	return SYS_PRX_RESIDENT;
}