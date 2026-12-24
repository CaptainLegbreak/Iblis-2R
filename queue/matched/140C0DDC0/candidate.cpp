// Under the object's lock: makes sure the entry table exists, then whether the current entry's state is 2.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C0DDC0
{
    unsigned char aUnknown00[0x40];
    int nState;                                   // 0x40
    unsigned char aUnknownTail[0x48 - 0x40 - 4];
};

struct MessageVector_14014EAF0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014014EAF0
    Entry_140C0DDC0* pEntries;                           // 0x08
    void* pEnd;                                   // 0x10
};

struct Object_140C0DDC0
{
    void* pUnknown00;                             // 0x00
    MessageVector_14014EAF0 tTable;                              // 0x08
    unsigned char aUnknown18[0x260 - 0x18];
    unsigned long long nCurrent;                  // 0x260
    unsigned char aUnknownPad[0x270 - 0x260 - 8];
    _RTL_SRWLOCK tLock;                           // 0x270
};


// 0x0000000140C0DDC0
bool sub_0000000140C0DDC0(Object_140C0DDC0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tTable.pEnd)
        (&pThis->tTable)->Resize(8);
    bool bResult = pThis->tTable.pEntries[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
