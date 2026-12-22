struct Color_140525560
{
    float r, g, b, a;

    Color_140525560(float fRed, float fGreen, float fBlue, float fAlpha)
        : r(fRed), g(fGreen), b(fBlue), a(fAlpha)
    {
    }
};

extern unsigned char g_0000000141EDE5D0[0x10000]; // 0x0000000141EDE5D0

void sub_0000000140525380(); // 0x0000000140525380

// Turns a packed colour into floats through the 256x256 blend table: the low byte picks the table row, the other three
// bytes are looked up in it, and the alpha comes in separately.
// 0x0000000140525560
Color_140525560 sub_0000000140525560(unsigned int nColor, unsigned char nAlpha)
{
    sub_0000000140525380();
    const unsigned char* pRow = &g_0000000141EDE5D0[(unsigned long long)(unsigned char)nColor << 8];
    return Color_140525560(pRow[(unsigned char)(nColor >> 8)] / 255.0f, pRow[(unsigned char)(nColor >> 16)] / 255.0f,
                           pRow[(unsigned char)(nColor >> 24)] / 255.0f, nAlpha / 255.0f);
}
