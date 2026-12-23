extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchange8, _InterlockedExchangeAdd, _InterlockedExchangePointer)

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
struct Owner_140901330
{
    void Add(void* pItem);   // 0x0000000140901330
};
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern char g_0000000141D0B978[];   // 0x0000000141D0B978
extern long g_0000000141E4AFCC;   // 0x0000000141E4AFCC

struct Releaser_14084C910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
};
extern Releaser_14084C910* g_0000000141EFC168;   // 0x0000000141EFC168

struct Resource_14084C910
{
    int n00;                            // 0x00
    volatile char nState;               // 0x04
    char pad05[3];
    void* pHandle;                      // 0x08
    void* pExternal;                    // 0x10
    void* pPayload;                     // 0x18
    char pad20[4];
    bool bDetached;                     // 0x24
    char pad25[0xCB];
    void* volatile pPending;            // 0xF0
    void* pCurrent;                     // 0xF8
};

// Marks the resource released (state 4), drops the live count if it was live, and hands every part it holds back.
// 0x000000014084C910
void sub_000000014084C910(Resource_14084C910* pThis)
{
    unsigned char nOld = _InterlockedExchange8(&pThis->nState, 4);
    if (!pThis->bDetached && nOld <= 1)
        _InterlockedExchangeAdd(&g_0000000141E4AFCC, -1);
    if (pThis->pHandle)
        ((Owner_140901330*)g_0000000141D0B978)->Add(pThis->pHandle);
    if (pThis->pExternal && g_0000000141EFC168)
        g_0000000141EFC168->Release(pThis->pExternal);
    if (pThis->pCurrent)
        sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x19, pThis->pCurrent);
    void* pPending = pThis->pPending;
    if (pPending && pPending != pThis->pCurrent)
        sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x19, pPending);
    if (pThis->pPayload)
        sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 0x14, pThis->pPayload);
    pThis->pHandle = nullptr;
    pThis->pExternal = nullptr;
    pThis->pCurrent = nullptr;
    _InterlockedExchangePointer(&pThis->pPending, nullptr);
    pThis->pPayload = nullptr;
}
