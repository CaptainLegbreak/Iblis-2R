struct sub_000000014005D7A0_Api
{
    unsigned char aUnknown00[0x58];
    int (*pfnGetPipe)();
    unsigned char aUnknown60[0x30];
    void* (*pfnFindInterface)(int nPipe, const char* szVersion);
};

struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs the Steam client table: this function also calls the pipe getter at +0x58, and the lookup at +0x90 takes the pipe as an int

// 0x000000014005D7A0
void sub_000000014005D7A0(void** ppUser)
{
    if ((*(sub_000000014005D7A0_Api**)&g_0000000141F40E20) != nullptr)
    {
        int nPipe = (*(sub_000000014005D7A0_Api**)&g_0000000141F40E20)->pfnGetPipe();
        sub_000000014005D7A0_Api* pApi = (*(sub_000000014005D7A0_Api**)&g_0000000141F40E20);
        if (pApi != nullptr)
        {
            void* (*pfnFind)(int nPipe, const char* szVersion) = pApi->pfnFindInterface;
            *ppUser = pfnFind(nPipe, "SteamUser023");
            return;
        }
    }
    *ppUser = nullptr;
}
