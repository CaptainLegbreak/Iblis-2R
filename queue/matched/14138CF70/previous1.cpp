extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Client_14138CF70
{
    char aUnk00[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char aUnkAC[0x1A0 - 0xAC];
    const char* pUrl;                       // 0x1A0
    unsigned long long nUrlSize;            // 0x1A8
};
struct Connection_14138CF70
{
    void* p00;                              // 0x00
    Client_14138CF70* pClient;              // 0x08
};
// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
extern const char g_00000001418021E8[];   // 0x00000001418021E8
unsigned long long sub_000000014005F220(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F220

// The default port for the connection's address: 443 when it starts with "wss://", otherwise 1119.
// 0x000000014138CF70
unsigned short sub_000000014138CF70(Connection_14138CF70* pConnection)
{
    Client_14138CF70* pClient = pConnection->pClient;
    if (pClient && (bool)((pClient->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    pClient = pConnection->pClient;
    if (sub_000000014005F220(pClient->pUrl, pClient->nUrlSize, g_00000001418021E8, 0, 6) == 0)
        return 443;
    return 1119;
}
