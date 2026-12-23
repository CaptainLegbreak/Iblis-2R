// Sends the client heartbeat (packet 0x6D) every 5 seconds, with a value read from a module named in the session data.
#include <windows.h>

struct Settings_077F30
{
    char prefix[12];                // +0x00
    unsigned int stamp;             // +0x0C
    char pad10[0x0C];
    unsigned int dwNextHeartbeat;   // +0x1C
    unsigned int dwLastHeartbeat;   // +0x20
    char pad24[0x0C];
    unsigned int nPing;             // +0x30
    char pad34[0x14];
    unsigned int dwEncodedName0;    // +0x48
    unsigned int dwEncodedName1;    // +0x4C
    unsigned int dwEncodedOffset;   // +0x50
    int bAwaitingReply;             // +0x54
    int bTimedOut;                  // +0x58
};

extern "C" IMAGE_DOS_HEADER __ImageBase;

extern Settings_077F30* g_0000000141E11688; // 0x0000000141E11688

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140145D30(const unsigned char* pData, unsigned long long nSize);   // 0x0000000140145D30

// 0x0000000140080190
void sub_0000000140080190()
{
    const DWORD dwTick = GetTickCount();
    if (g_0000000141E11688->dwNextHeartbeat >= dwTick)
        return;

    if (g_0000000141E11688->bAwaitingReply)
    {
        sub_0000000140BD1C10("\"Heartbeat\"", 4, "<>", 0, "Heartbeat timeout, disconnecting...");
        g_0000000141E11688->bTimedOut = 1;
    }

    struct Name0 { unsigned int v; } tName0;
    tName0.v = g_0000000141E11688->dwEncodedName0 * 0x470E31C1;
    const unsigned int nName1 = g_0000000141E11688->dwEncodedName1 * 0x470E31C1;
    unsigned long long nOffset = g_0000000141E11688->dwEncodedOffset * 0x470E31C1;
    unsigned int aName[3];
    ((char*)aName)[8] = 0;
    aName[0] = tName0.v;
    aName[1] = nName1;

    unsigned int nValue;
    if ((char)aName[0])
    {
        nValue = 0xCCCCCCCC;
        wchar_t szName[9];
        if (MultiByteToWideChar(CP_UTF8, 0, (const char*)aName, -1, szName, 9))
        {
            char* hModule = (char*)GetModuleHandleW(szName);
            if (hModule)
            {
                char* pAddress = (char*)&__ImageBase + nOffset;
                unsigned char aLow[2];
                unsigned char aHigh[2];
                if (ReadProcessMemory(GetCurrentProcess(), pAddress, aLow, 2, 0)
                    && ReadProcessMemory(GetCurrentProcess(), pAddress + 0x20, aHigh, 2, 0))
                {
                    nValue = aHigh[1];
                    nValue <<= 8;
                    nValue |= aHigh[0];
                    nValue <<= 8;
                    nValue |= aLow[1];
                    nValue <<= 8;
                    nValue |= aLow[0];
                }
            }
        }
    }
    else
    {
        nValue = 0;
    }

    {
    unsigned char aPacket[13];
    aPacket[0] = 0x6D;
    *(DWORD*)(aPacket + 1) = GetTickCount();
    *(unsigned int*)(aPacket + 5) = g_0000000141E11688->nPing >> 1;
    *(unsigned int*)(aPacket + 9) = nValue * 0xB640DE41;
    sub_0000000140145D30(aPacket, 13);
    }

    g_0000000141E11688->bAwaitingReply = 1;
    g_0000000141E11688->dwLastHeartbeat = dwTick;
    g_0000000141E11688->dwNextHeartbeat = dwTick + 5000;
}
