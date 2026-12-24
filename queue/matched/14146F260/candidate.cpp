struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_14146F260
{
    void* pObject;                         // 0x00
    RefCount_00000001407D5F40* pRefCount;  // 0x08

    ~SharedPtr_14146F260()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct InsertResult_141457B40
{
    void* pNode;                    // 0x00
    void* _unk08[2];                // 0x08
    bool bInserted;                 // 0x18
};

struct Set_141457B40
{
    void* pHead;
};
InsertResult_141457B40* sub_0000000141457B40(Set_141457B40* pSet, InsertResult_141457B40* pResult, SharedPtr_14146F260* pValue);   // 0x0000000141457B40

struct Registry_14146F260
{
    _RTL_SRWLOCK tLock;             // 0x00
    Set_141457B40 tSet;             // 0x08
};

// Adds the shared object to the set under the lock; true when it was not there before.
// 0x000000014146F260
bool sub_000000014146F260(Registry_14146F260* pRegistry, SharedPtr_14146F260 pValue)
{
    AcquireSRWLockExclusive(&pRegistry->tLock);
    InsertResult_141457B40 tResult;
    bool bInserted = sub_0000000141457B40(&pRegistry->tSet, &tResult, &pValue)->bInserted;
    ReleaseSRWLockExclusive(&pRegistry->tLock);
    return bInserted;
}
