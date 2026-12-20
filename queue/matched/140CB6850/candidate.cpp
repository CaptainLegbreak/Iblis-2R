// Loads the game palettes: data\global\Palette\<endgame or endgame2>\pal.dat and pal.pl2, the second set when the
// settings' byte at 0x5C is not 1.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_0000000140BC1560
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                         // 0x18
    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Settings_077F30
{
    char pad0[0x18];
    float f18;                                  // 0x18
    char pad1C[0x40];
    unsigned char n5C;                          // 0x5C
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

int PALETTE_LoadPalettes(void* context, const char* path);   // 0x00000001406D0650

// 0x0000000140CB6850
void sub_0000000140CB6850()
{
    Settings_077F30* pSettings = g_0000000141E11688;
    bool bEndgame = pSettings ? pSettings->n5C == 1 : false;
    const char* szSet = !bEndgame ? "endgame2" : "endgame";
    String_0000000140BC1560 tDat("%s\\Palette\\%s\\pal.dat", "data\\global", szSet);
    String_0000000140BC1560 tPl2("%s\\Palette\\%s\\pal.pl2", "data\\global", szSet);
    PALETTE_LoadPalettes(tDat.pData, tPl2.pData);
}
