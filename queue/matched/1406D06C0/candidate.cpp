struct PaletteEntry
{
    unsigned char r;                        // 0x00
    unsigned char g;                        // 0x01
    unsigned char b;                        // 0x02
    unsigned char a;                        // 0x03
};

struct Palette
{
    PaletteEntry entries[256];              // 0x000
};

extern Palette currentPalette;   // 0x0000000141DA0B00

// Returns the index of the palette colour nearest to (r, g, b) by squared distance.
// 0x00000001406D06C0
unsigned int sub_00000001406D06C0(unsigned char r, unsigned char g, unsigned char b)
{
    unsigned int nBest = 0;
    unsigned int nBestDistance = 0xFFFFFFFF;
    for (unsigned int i = 0; i < 256; ++i)
    {
        int dr = currentPalette.entries[i].r - r;
        int dg = currentPalette.entries[i].g - g;
        int db = currentPalette.entries[i].b - b;
        unsigned int nDistance = dr * dr + dg * dg + db * db;
        if (nDistance < nBestDistance)
        {
            nBestDistance = nDistance;
            nBest = i;
        }
    }
    return nBest;
}
