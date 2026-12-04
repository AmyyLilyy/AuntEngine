#include "AuntPalette.h"

// TODO: We should probably in future take the palette from a starting default image
// instead of doing whatever this is
int AuntPalette::paletteColors[MAIN_COLORS*SHADES*3] = {
    0,0,0,
    255,192,203,
    192,255,244,
    238,232,170,
    170,176,238,
    219,112,148,
    112,219,183,
    255,255,255,
    0,0,0,
    192,146,153,
    146,192,184,
    180,175,129,
    130,134,180,
    166,87,113,
    88,166,139,
    255,255,255,
    0,0,0,
    133,102,107,
    102,133,128,
    125,122,91,
    91,94,125,
    116,63,80,
    64,115,98,
    255,255,255,
    0,0,0,
    79,61,64,
    62,78,76,
    74,72,55,
    56,57,74,
    70,40,49,
    41,69,59,
    255,255,255
};
int AuntPalette::paletteLocation = 0;

void AuntPalette::SetPaletteArrayLocation(int loc)
{
    paletteLocation = loc;
}

int AuntPalette::GetPaletteArrayLocation()
{
    return paletteLocation;
}

palette &AuntPalette::GetPaletteColors()
{
    return paletteColors;
}
