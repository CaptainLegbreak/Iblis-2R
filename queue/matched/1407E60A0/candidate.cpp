// 0x00000001407E60A0  lane 2r-djd1
// Destructor: resets the vtable, releases the handle at +0x18, then drops the shared reference held at +0x08/+0x10
// (destroying the object on the last use and the control block on the last weak reference).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407E60A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0
extern const char g_000000014166CD18[];   // 0x000000014166CD18

struct Object_00000001407E60A0
{
    const void* pVtbl;                              // 0x00
    void* pObject;                                  // 0x08
    RefCount_00000001407E60A0* pRefCount;           // 0x10
    void* pHandle;                                  // 0x18
};

// 0x00000001407E60A0
void sub_00000001407E60A0(Object_00000001407E60A0* pThis)
{
    pThis->pVtbl = g_000000014166CD18;
    if (pThis->pHandle)
        sub_00000001409198E0((sub_00000001409198E0Strc*)pThis->pHandle);
    RefCount_00000001407E60A0* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
