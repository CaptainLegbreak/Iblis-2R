extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Client_1412FE070
{
    char aUnk00[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char aUnkAC[0x1A0 - 0xAC];
    const char* pUrl;                       // 0x1A0
    unsigned long long nUrlSize;            // 0x1A8
};
struct Connection_1412FE070
{
    void* p00;                              // 0x00
    Client_1412FE070* pClient;              // 0x08
};
// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000

// The default port for the connection's address: 443 when it starts with "wss://", otherwise 1119.
// 0x00000001412FE070
unsigned short sub_00000001412FE070(Connection_1412FE070* pConnection)
{
    Client_1412FE070* pClient = pConnection->pClient;
    if (pClient && (bool)((pClient->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    pClient = pConnection->pClient;
    if (sub_000000014005F000(pClient->pUrl, pClient->nUrlSize, "wss://", 0, 6) == 0)
        return 443;
    return 1119;
}
