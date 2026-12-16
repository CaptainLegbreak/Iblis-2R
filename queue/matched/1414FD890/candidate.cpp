struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1414FD890
{
    void* pObject;                         // 0x00
    RefCount_0000000140847080* pRefCount;  // 0x08

    ~SharedPtr_1414FD890()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct InsertResult_1414E6170
{
    void* pNode;                    // 0x00
    void* _unk08[2];                // 0x08
    bool bInserted;                 // 0x18
};

struct Set_1414E6170
{
    void* pHead;
};
InsertResult_1414E6170* sub_00000001414E6170(Set_1414E6170* pSet, InsertResult_1414E6170* pResult, SharedPtr_1414FD890* pValue);   // 0x00000001414E6170

struct Registry_1414FD890
{
    _RTL_SRWLOCK tLock;             // 0x00
    Set_1414E6170 tSet;             // 0x08
};

// Adds the shared object to the set under the lock; true when it was not there before.
// 0x00000001414FD890
bool sub_00000001414FD890(Registry_1414FD890* pRegistry, SharedPtr_1414FD890 pValue)
{
    AcquireSRWLockExclusive(&pRegistry->tLock);
    InsertResult_1414E6170 tResult;
    bool bInserted = sub_00000001414E6170(&pRegistry->tSet, &tResult, &pValue)->bInserted;
    ReleaseSRWLockExclusive(&pRegistry->tLock);
    return bInserted;
}
