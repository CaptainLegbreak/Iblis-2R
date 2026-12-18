// D2R-only: the index of the palette entry nearest to the colour (r, g, b), searched over the 256-entry RGBA
// palette. Written from the disassembly.

extern "C" unsigned char gatRGBAPalette[];                            // 0x0000000143446370

unsigned char sub_0000000141460440(const unsigned char* pPalette, int nEntries, int nRed, int nGreen, int nBlue);   // 0x0000000141460440

// 0x0000000140903FB0
unsigned char sub_0000000140903FB0(unsigned char nRed, unsigned char nGreen, unsigned char nBlue)
{
    return sub_0000000141460440(gatRGBAPalette, 256, nRed, nGreen, nBlue);
}
