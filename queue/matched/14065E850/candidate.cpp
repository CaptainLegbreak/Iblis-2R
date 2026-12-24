// When the request is set and no crash report is being written, sets the state flags, stamps the time and refreshes the current palette.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

extern int gbWritingCrashReport;   // 0x0000000141E08F1C
extern int g_0000000141E07BC8;   // 0x0000000141E07BC8
extern int g_0000000141E07B3C;   // 0x0000000141E07B3C
extern unsigned long g_0000000141E076DC;   // 0x0000000141E076DC
extern int g_0000000141996494;   // 0x0000000141996494
struct Palette;
extern Palette currentPalette;   // 0x0000000141CB18F0

void RefreshPalette(Palette* pPalette);   // 0x00000001404B6750

struct Request_000000014065E850
{
    char unk0x00[0x10];
    bool bActive;   // 0x10
};

// 0x000000014065E850
bool sub_000000014065E850(Request_000000014065E850* pRequest)
{
    if (pRequest->bActive && !gbWritingCrashReport)
    {
        g_0000000141E07BC8 = 1;
        g_0000000141E076DC = GetTickCount();
        g_0000000141E07B3C = 2;
        g_0000000141996494 = 1;
        RefreshPalette(&currentPalette);
    }
    return false;
}
