struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DCA58

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
struct sub_0000000140DB38F0_Object;
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

void sub_0000000140D81A20(int nValue);   // 0x0000000140D81A20
void sub_0000000140D81A30(void* pObject, int nValue);   // 0x0000000140D81A30
void sub_00000001407E6260();   // 0x00000001407E6260

struct Context_140D81A40
{
    sub_0000000140DB38F0_Object* pObject;   // 0x00
    void* pData;                            // 0x08
    bool bQueued;                           // 0x10
    char unk0x11[0x03];
    int nFirst;                             // 0x14
    int nSecond;                            // 0x18
    int nThird;                             // 0x1C
    char unk0x20[0x10];
    void (*pfnAlloc)(int);                  // 0x30
    void (*pfnRealloc)(void*, int);         // 0x38
    void (*pfnFree)();                      // 0x40
    char unk0x48[0x08];
    CRITICAL_SECTION* pLock;                // 0x50
};

// Hands a queued object back, resets the context to the default memory functions and deletes its lock.
// 0x0000000140D81A40
void sub_0000000140D81A40(Context_140D81A40* pContext)
{
    if (pContext->bQueued && pContext->pObject)
        sub_0000000140D81ED0(g_0000000141998658->pSettings, pContext->pObject);
    pContext->pObject = nullptr;
    pContext->pData = nullptr;
    pContext->nFirst = 0;
    pContext->nSecond = 0;
    pContext->nThird = 0;
    pContext->bQueued = false;
    pContext->pfnAlloc = sub_0000000140D81A20;
    pContext->pfnRealloc = sub_0000000140D81A30;
    pContext->pfnFree = sub_00000001407E6260;
    if (pContext->pLock)
    {
        DeleteCriticalSection(pContext->pLock);
        pContext->pLock = nullptr;
    }
}
