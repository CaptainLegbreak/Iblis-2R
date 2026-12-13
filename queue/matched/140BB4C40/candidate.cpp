// Fetches the Steam input interface for the current user through the client's lookup function, or null when there is no client.
struct sub_00000001407B6C00_Client
{
    char unk0x00[0x58];                                                  // +0x00
    int (*pGetUser)();                                                   // +0x58
    char unk0x60[0x30];                                                  // +0x60
    void* (*pFindInterface)(int nUser, const char* szVersion);           // +0x90
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

// 0x0000000140BB4C40
void sub_0000000140BB4C40(void** ppInterface)
{
    if (g_0000000141F40E20)
    {
        int nUser = g_0000000141F40E20->pGetUser();
        if (g_0000000141F40E20)
        {
            void* (*pFind)(int nUser, const char* szVersion) = g_0000000141F40E20->pFindInterface;
            *ppInterface = pFind(nUser, "SteamInput006");
            return;
        }
    }
    *ppInterface = nullptr;
}
