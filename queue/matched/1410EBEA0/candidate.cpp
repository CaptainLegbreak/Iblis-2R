extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001410EBE00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_00000001410EBE00
{
    void* pObject;                                  // 0x00
    RefCount_00000001410EBE00* pRefCount;           // 0x08
};

void sub_00000001410DE620(SharedPtr_00000001410EBE00* pResult);   // 0x00000001410DE620
struct Object_1410EBEA0
{
    virtual void Slot0();
    virtual bool Query();
};

// Drops one use of the shared object, destroying it (and its count block) on the last ones.
inline void Release_1410EBEA0(SharedPtr_00000001410EBE00& tShared)
{
    if (tShared.pRefCount && _InterlockedExchangeAdd(&tShared.pRefCount->nUses, -1) == 1)
    {
        RefCount_00000001410EBE00* pRefCount = tShared.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShared.pRefCount->DeleteThis();
    }
}

// Asks the shared object; false when there is none.
// 0x00000001410EBEA0
bool sub_00000001410EBEA0()
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> bool
    {
        SharedPtr_00000001410EBE00 tShared;
        sub_00000001410DE620(&tShared);
        if (tShared.pObject)
        {
            bool bResult = ((Object_1410EBEA0*)tShared.pObject)->Query();
            Release_1410EBEA0(tShared);
            return bResult;
        }
        Release_1410EBEA0(tShared);
        return false;
    }();
}
