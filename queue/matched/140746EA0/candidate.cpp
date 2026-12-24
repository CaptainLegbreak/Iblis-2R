struct sub_0000000140746EF0_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x30];                                              // +0x60
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

// 0x0000000140746EA0
void sub_0000000140746EA0(void** ppInterface)
{
    if (g_0000000141E51BB0)
    {
        unsigned int nUser = g_0000000141E51BB0->pGetUser();
        sub_0000000140746EF0_Client* pClient = g_0000000141E51BB0;
        if (pClient)
        {
            void* (*pFind)(void* pUser, const char* szVersion) = pClient->pFindInterface;
            *ppInterface = pFind((void*)(unsigned long long)nUser, "STEAMUSERSTATS_INTERFACE_VERSION012");
            return;
        }
    }
    *ppInterface = nullptr;
}
