// Destructor body: resets the vtable, deletes the owned object at +0x20, then drops the shared reference at +0x10/+0x18.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140857420
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

extern void* g_0000000141759E70[];   // 0x0000000141759E70
struct Object_88BA30;
Object_88BA30*sub_000000014088BA30(Object_88BA30*p,unsigned int flags);   // 0x000000014088BA30

struct Object_0000000140857420
{
    void** pVtbl;                               // 0x00
    char aPadding[0x08];
    void* pObject;                              // 0x10
    RefCount_0000000140857420* pRefCount;      // 0x18
    void* pOwned;                               // 0x20
};

// 0x0000000140857420
void sub_0000000140857420(Object_0000000140857420* pThis)
{
    pThis->pVtbl = g_0000000141759E70;
    if (pThis->pOwned)
        sub_000000014088BA30((Object_88BA30*)pThis->pOwned, 1);
    RefCount_0000000140857420* pOld = pThis->pRefCount;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
}
