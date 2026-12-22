struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140B62170
{
    char unk0x00[0x30];
    void* pKey;                             // 0x30
    char unk0x38[0x70 - 0x38];
};

struct Table_140B62170
{
    char unk0x00[0x08];
    unsigned int nEntries;                  // 0x08
    char unk0x0C[0x10 - 0x0C];
    _RTL_SRWLOCK tLock;                     // 0x10
    char unk0x18[0x28 - 0x18];
    Entry_140B62170* pEntries;              // 0x28
};

struct Manager_140B62170
{
    char unk0x00[0x18];
    void* pSource;                          // 0x18
    char unk0x20[0x30 - 0x20];
    Table_140B62170* pTable;                // 0x30
};

unsigned char sub_0000000140B75820(void* pSource, void* pKey, int* pValue);   // 0x0000000140B75820
bool sub_0000000140B61DB0(Manager_140B62170* pThis, Entry_140B62170* pEntry, int nValue, unsigned char nState);   // 0x0000000140B61DB0

// Looks the key up in the source, finds its entry in the table under the table's lock and hands both on (state 6 is
// passed as 0).
// 0x0000000140B62170
bool sub_0000000140B62170(Manager_140B62170* pThis, void* pUnused, void* pKey)
{
    int nValue;
    const unsigned char nResult = sub_0000000140B75820(pThis->pSource, pKey, &nValue);
    Table_140B62170& tTable = *pThis->pTable;
    const unsigned char nState = nResult == 6 ? 0 : nResult;
    Entry_140B62170* pFound = nullptr;
    AcquireSRWLockExclusive(&tTable.tLock);
    for (unsigned int i = 0; i < tTable.nEntries; ++i)
    {
        Entry_140B62170* pEntry = &tTable.pEntries[i];
        if (pEntry->pKey == pKey)
        {
            pFound = pEntry;
            break;
        }
    }
    ReleaseSRWLockExclusive(&tTable.tLock);
    return sub_0000000140B61DB0(pThis, pFound, nValue, nState);
}
