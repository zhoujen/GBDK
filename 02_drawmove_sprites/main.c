#include <gb/gb.h>
#include "SimpleSprite.h"
#include <types.h>

uint8_t spriteX,spriteY;
int8_t velocityX,velocityY;

void main(void)
{
    DISPLAY_ON;
    SHOW_SPRITES;
    
    set_sprite_data(0, 1, SimpleSprite); // Load the sprite data from the SimpleSprite array into sprite memory
    set_sprite_tile(0, 0); // Set the first sprite tile to the first tile in the SimpleSprite array)
    move_sprite(0, 84, 88); // Move the sprite to position (84, 88) on the screen
    
    // Set the sprite's default position
    spriteX = 80;
    spriteY = 72;

    // Set our default velocity to be down and to the right
    velocityX = 1;
    velocityY = 1;

    // Loop forever
    while(1) {

        // Apply our velocity
        spriteX += velocityX;
        spriteY += velocityY;

        // When we get too far to the right while moving to the right
        if( spriteX > 156 && velocityX > 0){

            // Switch directions for our velocity
            velocityX = -velocityX;

            // Clamp our x position back fown to 156 so we don't go past the edge
            spriteX = 156;
        }

        // When we get too dar down on the screen while moving downwards
        if(spriteY > 140 && velocityY > 0){

            // Switch directions for our Y velocity
            velocityY = -velocityY;
            
            // Clamp our y position back down to 144 so we don't go past the edge
            spriteY = 140;
        }

        // When we get too far to the left while moving to the left
        if(spriteX < 4 && velocityX < 0){

            // Switch directions for our X velocity
            velocityX = -velocityX;

            // Clamp our x position back up to 4 so we don't go past the edge
            spriteX = 4;
        }

        // When we get too far towards the top of the screen while moving upwards
        if(spriteY < 4 && velocityY < 0){

            // Switch directions for our y velocity
            velocityY=-velocityY;

            // Clamp our y position back up to 4 so we don't go past the edge
            spriteY=4;
        }

        // Position the first sprite at our spriteX and spriteY
        // All sprites are render 8 pixels to the left of their x position and 16 pixels ABOVE their actual y position
        // This means an object rendered at 0,0 will not be visible
        // x+5 and y+12 will center the 8x8 tile at our x and y position
        move_sprite(0, spriteX + 4, spriteY + 12);
    
		// Done processing, yield CPU and wait for start of next frame
        wait_vbl_done();
    }
}
