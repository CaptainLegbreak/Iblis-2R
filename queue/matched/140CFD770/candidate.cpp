struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154EA40

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
struct sub_0000000140D2F620_Object;
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
void sub_0000000140CFDC00(void* pQueue, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00

void sub_0000000140CFD750(int nValue);   // 0x0000000140CFD750
void sub_0000000140CFD760(void* pObject, int nValue);   // 0x0000000140CFD760
void sub_0000000140775140();   // 0x0000000140775140

struct Context_140CFD770
{
    sub_0000000140D2F620_Object* pObject;   // 0x00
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
// 0x0000000140CFD770
void sub_0000000140CFD770(Context_140CFD770* pContext)
{
    if (pContext->bQueued && pContext->pObject)
        sub_0000000140CFDC00(g_00000001418A95B8->pSettings, pContext->pObject);
    pContext->pObject = nullptr;
    pContext->pData = nullptr;
    pContext->nFirst = 0;
    pContext->nSecond = 0;
    pContext->nThird = 0;
    pContext->bQueued = false;
    pContext->pfnAlloc = sub_0000000140CFD750;
    pContext->pfnRealloc = sub_0000000140CFD760;
    pContext->pfnFree = sub_0000000140775140;
    if (pContext->pLock)
    {
        DeleteCriticalSection(pContext->pLock);
        pContext->pLock = nullptr;
    }
}
