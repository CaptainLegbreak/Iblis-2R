// When the request is set and no crash report is being written, sets the state flags, stamps the time and refreshes the current palette.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

extern int gbWritingCrashReport;   // 0x0000000141EF818C
extern int g_0000000141EF7030;   // 0x0000000141EF7030
extern int g_0000000141EF6DA4;   // 0x0000000141EF6DA4
extern unsigned long g_0000000141EF6944;   // 0x0000000141EF6944
extern int g_00000001419F5B4C;   // 0x00000001419F5B4C
struct Palette;
extern Palette currentPalette;   // 0x0000000141DA0B00

void RefreshPalette(Palette* pPalette);   // 0x0000000140525020

struct Request_00000001406CE430
{
    char unk0x00[0x10];
    bool bActive;   // 0x10
};

// 0x00000001406CE430
bool sub_00000001406CE430(Request_00000001406CE430* pRequest)
{
    if (pRequest->bActive && !gbWritingCrashReport)
    {
        g_0000000141EF7030 = 1;
        g_0000000141EF6944 = GetTickCount();
        g_0000000141EF6DA4 = 2;
        g_00000001419F5B4C = 1;
        RefreshPalette(&currentPalette);
    }
    return false;
}
