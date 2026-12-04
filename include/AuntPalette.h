#pragma once

#include <raylib.h>

#define MAIN_COLORS (8)
#define SHADES (4)

typedef int palette[MAIN_COLORS*SHADES*3];

class AuntPalette {
public:
    static void SetPaletteArrayLocation(int loc);
    static int GetPaletteArrayLocation();
    static palette &GetPaletteColors();
private:
    static palette paletteColors;
    static int paletteLocation;
};
