#include <gb/gb.h>
#include "SimpleSprite.h"

uint8_t spriteX,spriteY;
int8_t velocityX,velocityY;
uint8_t joypadCurrent = 0, joypadPrevious = 0;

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
    velocityX = 0;
    velocityY = 0;

    // Loop forever
    while(1) {

        // Check the joypad input twice
        // Never call "joypad()" more than once per frame, as it will return the same value
        // Save its current value and check that variable
        joypadPrevious = joypadCurrent;
        joypadCurrent = joypad(); // Read the current state of the joypad   

        // If the right button on the d-pad is held down
        if(joypadCurrent & J_RIGHT) {

            // Positive x velocity to move to the right
            velocityX = 1;

        // If the left button on the d-pad is held down
        } else if(joypadCurrent & J_LEFT) {

            // Negative x velocity to move to the left
            velocityX = -1;

        } else {

            // Zero x velocity = no horizontal movement
            velocityX = 0;

        }

        // If the up button on the d-pad is held down
        if(joypadCurrent & J_UP) {

            // Negative y velocity to move up
            velocityY = -1;
        
        // If the down button on the d-pad is held down
        } else if(joypadCurrent & J_DOWN) {

            // Positive y velocity to move down
            velocityY = 1;

        } else {

            // Zero y velocity = no vertical movement
            velocityY = 0;

        }


        spriteX += velocityX;
        spriteY += velocityY;

        // Position the first sprite at our spriteX and spriteY
        // All sprites are render 8 pixels to the left of their x position and 16 pixels ABOVE their actual y position
        // This means an object rendered at 0,0 will not be visible
        // x+5 and y+12 will center the 8x8 tile at our x and y position
        move_sprite(0, spriteX + 4, spriteY + 12);
    
		// Done processing, yield CPU and wait for start of next frame
        wait_vbl_done();
    }
}
