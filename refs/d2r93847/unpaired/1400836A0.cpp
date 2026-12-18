// From Iblis-Codex's GAME_LoadLoadingPalette (1.14d 0x00454740, Source/D2Client/GAME/Game.cpp). D2R
// takes an object (its +0x168 member and the object itself go to two D2R calls) and does more work
// around the palette load; those calls are declared by address only.
struct D2RLoadingStrc
{
    unsigned char unk0x00[0x168];
    void* p0x168;
};

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0
unsigned char* sub_0000000140E21140();       // 0x0000000140E21140
int sub_0000000140083940(char* szDest, const char* szFormat, ...);   // 0x0000000140083940
int D2Win_10028(const char* pszPalDatFilename, const char* pszPalPL2Filename);   // 0x0000000140904280
void sub_000000014144B550();                 // 0x000000014144B550
void sub_00000001400EDA60(int a1, int a2);   // 0x00000001400EDA60
void sub_0000000140859700(void* p, int a2);  // 0x0000000140859700
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

extern "C" unsigned long long g_0000000142292EB0;   // 0x0000000142292EB0
extern "C" long long g_0000000142292EB8;            // 0x0000000142292EB8

// 0x00000001400836A0
void GAME_LoadLoadingPalette(D2RLoadingStrc* pLoading)
{
    g_0000000142292EB0 = sub_000000014122C2C0();
    g_0000000142292EB8 = -1;
    *(unsigned short*)(sub_0000000140E21140() + 0x8F0A) = 2;

    char szPl2[0x104];
    char szPalette[0x104];
    sub_0000000140083940(szPalette, "%s\\Palette\\Loading\\pal.dat", "data\\global");
    sub_0000000140083940(szPl2, "%s\\Palette\\Loading\\pal.pl2", "data\\global");
    D2Win_10028(szPalette, szPl2);
    sub_000000014144B550();
    sub_00000001400EDA60(0, 0);
    if (pLoading->p0x168)
    {
        sub_0000000140859700(pLoading->p0x168, 0);
    }
    sub_0000000140856C70(pLoading);
}
