// Fetches the Steam input interface for the current user through the client's lookup function, or null when there is no client.
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x58];                                                  // +0x00
    int (*pGetUser)();                                                   // +0x58
    char unk0x60[0x30];                                                  // +0x60
    void* (*pFindInterface)(int nUser, const char* szVersion);           // +0x90
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

// 0x0000000140B3ACD0
void sub_0000000140B3ACD0(void** ppInterface)
{
    if (g_0000000141E51BB0)
    {
        int nUser = g_0000000141E51BB0->pGetUser();
        if (g_0000000141E51BB0)
        {
            void* (*pFind)(int nUser, const char* szVersion) = g_0000000141E51BB0->pFindInterface;
            *ppInterface = pFind(nUser, "SteamInput006");
            return;
        }
    }
    *ppInterface = nullptr;
}
