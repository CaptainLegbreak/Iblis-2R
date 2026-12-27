// Takes a handle by value: if it holds an object, removes the object's key (+0x18) from the owner's set under its
// lock. Then the handle's destructor clears its back pointer and drops its reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Guard_140AB9F50
{
    _RTL_SRWLOCK& tLock;

    Guard_140AB9F50(_RTL_SRWLOCK& tOther) : tLock(tOther) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140AB9F50() { ReleaseSRWLockExclusive(&tLock); }
};
struct Shared_140AB9F50
{
public:
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
    unsigned char pad0C[0x18 - 0x0C];
    unsigned long long nKey;                // 0x18
};

struct Handle_140AB9F50
{
    Shared_140AB9F50* pShared;              // 0x00
    void** ppBack;                          // 0x08

    ~Handle_140AB9F50()
    {
        if (ppBack)
            *ppBack = nullptr;
        Shared_140AB9F50* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            _ReadWriteBarrier();   // non-original: emits no code, keeps the two copies of the destructor apart
            p->Destroy();
        }
    }
};

struct KeySet_140AB9F50;
// non-original: noalias stands in for what the whole-program build knew about the callee
__declspec(noalias) void sub_0000000140ABA2E0(KeySet_140AB9F50* pSet, unsigned long long* pKey);   // 0x0000000140ABA2E0

struct Owner_140AB9F50
{
    void* pVtbl;                            // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    void* pUnk10;                           // 0x10
    unsigned char aSet[1];                  // 0x18

    void Remove(Handle_140AB9F50 tHandle);
};

// 0x0000000140AB9F50
void Owner_140AB9F50::Remove(Handle_140AB9F50 tHandle)
{
    if (!tHandle.pShared)
        return;
    {
        Guard_140AB9F50 tGuard(tLock);
        unsigned long long nKey = tHandle.pShared->nKey;
        sub_0000000140ABA2E0((KeySet_140AB9F50*)aSet, &nKey);
    }
}
