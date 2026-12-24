// Fetches the Steam utils interface through the client's lookup function, or null when there is no client.
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x90];                                              // +0x00
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

// 0x0000000140746EF0
void sub_0000000140746EF0(void** ppInterface)
{
    sub_0000000140746EF0_Client* pClient = g_0000000141E51BB0;
    if (pClient)
    {
        void* (*pFind)(void* pUser, const char* szVersion) = pClient->pFindInterface;
        *ppInterface = pFind(nullptr, "SteamUtils010");
    }
    else
        *ppInterface = nullptr;
}
