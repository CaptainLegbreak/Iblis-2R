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
struct Object_1410E6C20;
int sub_00000001410E6C20(Object_1410E6C20* pObject, void* pArgument, unsigned short nValue);   // 0x00000001410E6C20

// Drops one use of the shared object, destroying it (and its count block) on the last ones.
inline void Release_1410EBBC0(SharedPtr_00000001410EBE00& tShared)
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

// Passes the request to the shared object; 0x3F4 when there is none.
// 0x00000001410EBBC0
int sub_00000001410EBBC0(void* pUnused1, void* pUnused2, void* pArgument, unsigned short nValue)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> int
    {
        SharedPtr_00000001410EBE00 tShared;
        sub_00000001410DE620(&tShared);
        if (tShared.pObject)
        {
            int nResult = sub_00000001410E6C20((Object_1410E6C20*)tShared.pObject, pArgument, nValue);
            Release_1410EBBC0(tShared);
            return nResult;
        }
        Release_1410EBBC0(tShared);
        return 0x3F4;
    }();
}
