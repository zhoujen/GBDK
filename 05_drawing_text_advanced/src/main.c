#include <gbdk/platform.h>
#include <stdint.h>
#include <string.h>
#include "Font.h"
#include "Dialoguebox.h"

#define DIALOG_BOX_HEIGHT 5
#define BYTES_PER_TILE 1

#define TILE_SIZE_BYTES (BYTES_PER_TILE * 16)
#define INNER_DIALOGUE_BOX_WIDTH (DEVICE_SCREEN_WIDTH - 2)

int16_t windowyYPosition = 0;
uint8_t fontTilesStart = 0;

uint8_t joypadCurrent = 0, joypadPrevious = 0;

uint8_t loadedCharacters[Font_tile_Count];
uint8_t LoadedCharactersCount = 0;


uint8_t GetCharacterVRamTile(char character) {

    uint8_t vramTile=0;


    // Char's can be interpreted as integers
    // We don't need to map every alpha-numeric character
    // We can use basic math to simplify A-Z and 0-9
    if(character >='a'&&character <= 'z')vramTile = (character-'a')+1;
    else if(character >= 'A'&&character <= 'Z')vramTile = (character-'A')+1;
    else if(character >= '0'&&character <= '9')vramTile = (character-'0')+27;
    else {
        switch(character) {
            case '!': vramTile = 37; break;
            case ':': vramTile = 38; break;
            case '?': vramTile = 39; break;
            case '/': vramTile = 40; break;
            case '=': vramTile = 41; break;
            case ',': vramTile = 42; break;
            case '.': vramTile = 43; break;
            case '<': vramTile = 44; break;
            case '>': vramTile = 45; break;
        }
    }

    return vramTile;

}

uint8_t IsAlphaNumeric(char character){
    // Return true for a-z, A-Z and 0-9
    if(character >= 'a' && character <= 'z') return TRUE;
    else if(character >= 'A' && character ) return TRUE;
    else if (character >= '0' && character <= '9') return TRUE;

    return FALSE;
}

void DrawText(uint8_t column, uint8_t row, char* text){

    // Get the address of the first tile in the row
    uint8_t* vramAddress = get_bkg_xy_addr(column,row);

    // If the text is longer than the screen, we will just draw it until the end
    uint16_t index = 0;

    // Loop through the text until we hit the end
    while(text[index]!='\0'){

        // If we hit the end of the screen, stop drawing
        char character = text[index];

        // Draw our character at the address
        // THEN, increment the address
        uint8_t vramTile = GetCharacterVRamTile(character);

        set_vram_byte(vramAddress++,vramTile);

        // increment the address by one tile
        index++;

        // Play a typewriter sound effect    
        NR10_REG = 0x34;
        NR11_REG = 0x81;
        NR12_REG = 0x41;
        NR13_REG = 0x7F;
        NR14_REG = 0x86;

        // Wait two frames
        // This creates the typewriter effect
        // Increase the aount of 'vsyncs' to increase the delay per character
        vsync();
        vsync();
    }
}


void main(void)
{
    SHOW_BKG;

    set_native_tile_data(0,Font_TILE_COUNT,Font_tiles);

    fill_bkg_rect(0,0,DEVICE_SCREEN_WIDTH,DEVICE_SCREEN_HEIGHT,0);

    // We'll pass zero for the final argument, to draw the text instantly
    DrawText(1,1,"GBDK Text Example");
}
