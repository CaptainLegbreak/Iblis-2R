// Fetches the Steam utils interface through the client's lookup function, or null when there is no client.
struct sub_00000001407B6C00_Client
{
    char unk0x00[0x90];                                              // +0x00
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

// 0x00000001407B6C00
void sub_00000001407B6C00(void** ppInterface)
{
    sub_00000001407B6C00_Client* pClient = g_0000000141F40E20;
    if (pClient)
    {
        void* (*pFind)(void* pUser, const char* szVersion) = pClient->pFindInterface;
        *ppInterface = pFind(nullptr, "SteamUtils010");
    }
    else
        *ppInterface = nullptr;
}
