struct sub_00000001407B6C00_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x20];                                              // +0x60
    void (*pRelease)(void* pObject);                                 // +0x80
    char unk0x88[0x8];                                               // +0x88
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern void* g_0000000141EFA848;   // 0x0000000141EFA848
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern int g_0000000141EF7D84;   // 0x0000000141EF7D84

// 0x00000001407C48F0
void sub_00000001407C48F0()
{
    WaitForSingleObject(g_0000000141EFA848, 0xFFFFFFFF);
    CloseHandle(g_0000000141EFA848);
    g_0000000141EFA848 = nullptr;
    if (g_0000000141F40E20)
        g_0000000141F40E20->pRelease(g_000000014198BDE8);
    g_0000000141EF7D84 = 0;
}
