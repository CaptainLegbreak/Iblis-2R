// Takes a handle by value: if it holds an object, removes the object's key (+0x18) from the owner's set under its
// lock. Then the handle's destructor clears its back pointer and drops its reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

class Shared_140B33F10
{
public:
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
    unsigned char pad0C[0x18 - 0x0C];
    unsigned long long nKey;                // 0x18
};

struct Handle_140B33F10
{
    Shared_140B33F10* pShared;              // 0x00
    void** ppBack;                          // 0x08

    ~Handle_140B33F10()
    {
        if (ppBack)
            *ppBack = nullptr;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct KeySet_140B33F10;
void sub_0000000140B342A0(KeySet_140B33F10* pSet, unsigned long long* pKey);   // 0x0000000140B342A0

struct Owner_140B33F10
{
    void* pVtbl;                            // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    void* pUnk10;                           // 0x10
    unsigned char aSet[1];                  // 0x18

    void Remove(Handle_140B33F10 tHandle);
};

// 0x0000000140B33F10
void Owner_140B33F10::Remove(Handle_140B33F10 tHandle)
{
    if (!tHandle.pShared)
        return;
    AcquireSRWLockExclusive(&tLock);
    unsigned long long nKey = tHandle.pShared->nKey;
    sub_0000000140B342A0((KeySet_140B33F10*)aSet, &nKey);
    ReleaseSRWLockExclusive(&tLock);
}
