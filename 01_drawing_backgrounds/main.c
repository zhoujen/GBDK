#include <gb/gb.h>
#include <stdint.h>
#include "LaroldsJubilantJunkyard.h"

void main(void)
{
    DISPLAY_ON;

    SHOW_BKG;
    // Use HIDE_BKG; to turn the background OFF

    set_bkg_data(0, 178, LaroldsJubilantJunkyard_data);

    set_bkg_tiles(0, 0, 20, 18, LaroldsJubilantJunkyard_map_plane0);

    // Loop forever
    while(1) {

        // Game main loop processing goes here

		// Done processing, yield CPU and wait for start of next frame
        wait_vbl_done();
    }
}
