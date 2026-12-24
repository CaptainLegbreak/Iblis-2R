// Destructor body: resets the vtable, deletes the owned object at +0x20, then drops the shared reference at +0x10/+0x18.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407E6270
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

extern void* g_000000014166CCC8[];   // 0x000000014166CCC8
struct Object_88BA30;
Object_88BA30*sub_000000014081A630(Object_88BA30*p,unsigned int flags);   // 0x000000014081A630

struct Object_00000001407E6270
{
    void** pVtbl;                               // 0x00
    char aPadding[0x08];
    void* pObject;                              // 0x10
    RefCount_00000001407E6270* pRefCount;      // 0x18
    void* pOwned;                               // 0x20
};

// 0x00000001407E6270
void sub_00000001407E6270(Object_00000001407E6270* pThis)
{
    pThis->pVtbl = g_000000014166CCC8;
    if (pThis->pOwned)
        sub_000000014081A630((Object_88BA30*)pThis->pOwned, 1);
    RefCount_00000001407E6270* pOld = pThis->pRefCount;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
}
