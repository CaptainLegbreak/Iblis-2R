struct sub_00000001407B6C00_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x30];                                              // +0x60
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

// 0x00000001407B6BB0
void sub_00000001407B6BB0(void** ppInterface)
{
    if (g_0000000141F40E20)
    {
        unsigned int nUser = g_0000000141F40E20->pGetUser();
        sub_00000001407B6C00_Client* pClient = g_0000000141F40E20;
        if (pClient)
        {
            void* (*pFind)(void* pUser, const char* szVersion) = pClient->pFindInterface;
            *ppInterface = pFind((void*)(unsigned long long)nUser, "STEAMUSERSTATS_INTERFACE_VERSION012");
            return;
        }
    }
    *ppInterface = nullptr;
}
