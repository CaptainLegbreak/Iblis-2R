struct sub_0000000140746EF0_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x20];                                              // +0x60
    void (*pRelease)(void* pObject);                                 // +0x80
    char unk0x88[0x8];                                               // +0x88
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern void* g_0000000141E0B5D8;   // 0x0000000141E0B5D8
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern int g_0000000141E08B14;   // 0x0000000141E08B14

// 0x0000000140753D20
void sub_0000000140753D20()
{
    WaitForSingleObject(g_0000000141E0B5D8, 0xFFFFFFFF);
    CloseHandle(g_0000000141E0B5D8);
    g_0000000141E0B5D8 = nullptr;
    if (g_0000000141E51BB0)
        g_0000000141E51BB0->pRelease(g_000000014189CDE8);
    g_0000000141E08B14 = 0;
}
