// Under the object's lock: makes sure the entry table exists, then whether the current entry's state is 2.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C0DBA0
{
    unsigned char aUnknown00[0x38];
    int nState;                                   // 0x38
    unsigned char aUnknownTail[0x40 - 0x38 - 4];
};

struct MessageVector_14014E8F0
{
    void sub_000000014014E8F0(unsigned long long nNewSize);   // 0x000000014014E8F0
    Entry_140C0DBA0* pEntries;                           // 0x08
    void* pEnd;                                   // 0x10
};

struct Object_140C0DBA0
{
    void* pUnknown00;                             // 0x00
    MessageVector_14014E8F0 tTable;                              // 0x08
    unsigned char aUnknown18[0x120 - 0x18];
    unsigned long long nCurrent;                  // 0x120
    unsigned char aUnknownPad[0x130 - 0x120 - 8];
    _RTL_SRWLOCK tLock;                           // 0x130
};


// 0x0000000140C0DBA0
bool sub_0000000140C0DBA0(Object_140C0DBA0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tTable.pEnd)
        (&pThis->tTable)->sub_000000014014E8F0(4);
    bool bResult = pThis->tTable.pEntries[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
