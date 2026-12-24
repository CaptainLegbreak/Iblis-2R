// 0x0000000140AE1770  lane 2r-djd1
// Removes one key from an object's keyed set under the object's lock; returns 6 when the object is missing or not
// active, 0 otherwise.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Result_140AE1D90
{
    void* pNode;
    bool bDone;
};

void sub_0000000140AE1D90(void* pSet, Result_140AE1D90* pResult, void* const* pKey);   // 0x0000000140AE1D90

struct Object_140AE1770
{
    char unk0x00[0xC];
    volatile bool bActive;             // +0x0C
    char unk0x0D[0xB8 - 0xD];
    _RTL_SRWLOCK tLock;         // +0xB8
    char tSet[0x8];             // +0xC0
};

// 0x0000000140AE1770
int sub_0000000140AE1770(Object_140AE1770* pObject, void* pKey)
{
    if (!pObject || !pObject->bActive)
        return 6;
    AcquireSRWLockExclusive(&pObject->tLock);
    Result_140AE1D90 tResult;
    sub_0000000140AE1D90(pObject->tSet, &tResult, &pKey);
    ReleaseSRWLockExclusive(&pObject->tLock);
    return 0;
}
