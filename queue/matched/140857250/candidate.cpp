// 0x0000000140857250  lane 2r-djd1
// Destructor: resets the vtable, releases the handle at +0x18, then drops the shared reference held at +0x08/+0x10
// (destroying the object on the last use and the control block on the last weak reference).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140857250
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480
extern const char g_0000000141759EC0[];   // 0x0000000141759EC0

struct Object_0000000140857250
{
    const void* pVtbl;                              // 0x00
    void* pObject;                                  // 0x08
    RefCount_0000000140857250* pRefCount;           // 0x10
    void* pHandle;                                  // 0x18
};

// 0x0000000140857250
void sub_0000000140857250(Object_0000000140857250* pThis)
{
    pThis->pVtbl = g_0000000141759EC0;
    if (pThis->pHandle)
        sub_000000014098C480((sub_000000014098C480Strc*)pThis->pHandle);
    RefCount_0000000140857250* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
