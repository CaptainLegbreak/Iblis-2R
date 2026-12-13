// Under the lock: makes sure the entry array has at least one entry, then reports whether the current entry's
// state at 0x88 is 2.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_0000000140C8CAD0
{
    char pad00[0x88];
    int nState;           // 0x88
    char pad8C[4];
};

struct EntryArray_0000000140C8CAD0
{
    Entry_0000000140C8CAD0* pData;   // 0x00
    unsigned long long nCount;       // 0x08
};

void sub_000000014006ADF0(EntryArray_0000000140C8CAD0* pArray, unsigned long long nCount);   // 0x000000014006ADF0

struct Object_0000000140C8CAD0
{
    char pad00[8];
    EntryArray_0000000140C8CAD0 tEntries;   // 0x08
    char pad18[0x98];
    unsigned long long nCurrent;            // 0xB0
    char padB8[8];
    _RTL_SRWLOCK tLock;                     // 0xC0
};

// 0x0000000140C8CAD0
bool sub_0000000140C8CAD0(Object_0000000140C8CAD0* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    if (pObject->tEntries.nCount == 0)
        sub_000000014006ADF0(&pObject->tEntries, 1);
    bool bResult = pObject->tEntries.pData[pObject->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bResult;
}
