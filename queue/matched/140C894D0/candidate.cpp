// Under the object's lock: makes sure the entry table exists, then whether the current entry's state is 2.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C894D0
{
    unsigned char aUnknown00[0x38];
    int nState;                                   // 0x38
    unsigned char aUnknownTail[0x40 - 0x38 - 4];
};

struct Table_140C894D0
{
    Entry_140C894D0* pEntries;                           // 0x08
    void* pEnd;                                   // 0x10
};

struct Object_140C894D0
{
    void* pUnknown00;                             // 0x00
    Table_140C894D0 tTable;                              // 0x08
    unsigned char aUnknown18[0x120 - 0x18];
    unsigned long long nCurrent;                  // 0x120
    unsigned char aUnknownPad[0x130 - 0x120 - 8];
    _RTL_SRWLOCK tLock;                           // 0x130
};

void sub_0000000140183250(Table_140C894D0* pTable, int nCount);   // 0x0000000140183250

// 0x0000000140C894D0
bool sub_0000000140C894D0(Object_140C894D0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tTable.pEnd)
        sub_0000000140183250(&pThis->tTable, 4);
    bool bResult = pThis->tTable.pEntries[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
