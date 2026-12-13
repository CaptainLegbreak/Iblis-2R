// 0x0000000140B5B6D0  lane 2r-djd1
// Removes one key from an object's keyed set under the object's lock; returns 6 when the object is missing or not
// active, 0 otherwise.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Result_140B5BCF0
{
    void* pNode;
    bool bDone;
};

void sub_0000000140B5BCF0(void* pSet, Result_140B5BCF0* pResult, void* const* pKey);   // 0x0000000140B5BCF0

struct Object_140B5B6D0
{
    char unk0x00[0xC];
    volatile bool bActive;             // +0x0C
    char unk0x0D[0xB8 - 0xD];
    _RTL_SRWLOCK tLock;         // +0xB8
    char tSet[0x8];             // +0xC0
};

// 0x0000000140B5B6D0
int sub_0000000140B5B6D0(Object_140B5B6D0* pObject, void* pKey)
{
    if (!pObject || !pObject->bActive)
        return 6;
    AcquireSRWLockExclusive(&pObject->tLock);
    Result_140B5BCF0 tResult;
    sub_0000000140B5BCF0(pObject->tSet, &tResult, &pKey);
    ReleaseSRWLockExclusive(&pObject->tLock);
    return 0;
}
