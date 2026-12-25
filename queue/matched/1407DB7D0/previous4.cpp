extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchange8, _InterlockedExchangeAdd, _InterlockedExchangePointer)

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
struct Owner_14088FD90
{
    void Add(void* pItem);   // 0x000000014088FD90
};
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
extern long g_0000000141D5BD1C;   // 0x0000000141D5BD1C

struct Releaser_1407DB7D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
};
extern Releaser_1407DB7D0* g_0000000141E0CEF8;   // 0x0000000141E0CEF8

struct Resource_1407DB7D0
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
// 0x00000001407DB7D0
void sub_00000001407DB7D0(Resource_1407DB7D0* pThis)
{
    unsigned char nOld = _InterlockedExchange8(&pThis->nState, 4);
    if (!pThis->bDetached && nOld <= 1)
        _InterlockedExchangeAdd(&g_0000000141D5BD1C, -1);
    if (pThis->pHandle)
        ((Owner_14088FD90*)g_0000000141C1C7A8)->Add(pThis->pHandle);
    if (pThis->pExternal && g_0000000141E0CEF8)
        g_0000000141E0CEF8->Release(pThis->pExternal);
    if (pThis->pCurrent)
        sub_00000001409A3300(&g_0000000141C1D818, 0x19, pThis->pCurrent);
    void* pPending = pThis->pPending;
    if (pPending && pPending != pThis->pCurrent)
        sub_00000001409A3300(&g_0000000141C1D818, 0x19, pPending);
    if (pThis->pPayload)
        sub_00000001409A3300(&g_0000000141C1D818, 0x14, pThis->pPayload);
    pThis->pHandle = nullptr;
    pThis->pExternal = nullptr;
    pThis->pCurrent = nullptr;
    _InterlockedExchangePointer(&pThis->pPending, nullptr);
    pThis->pPayload = nullptr;
}
