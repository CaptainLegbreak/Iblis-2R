// Builds an entry for the given key; when that succeeds, adds it to the table under the lock. Returns whether it was added.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Entry_1415017A0
{
    void* apData[5];
    ~Entry_1415017A0();   // 0x0000000141500A70
};

struct Built_1415017A0
{
    bool bOk;                       // 0x00
    Entry_1415017A0 tEntry;         // 0x08
};

Built_1415017A0 sub_000000014150F890(void* pKey, int nKind);   // 0x000000014150F890

struct Table_1415017A0
{
    void operator=(Entry_1415017A0* pEntry);   // 0x0000000141500B50
};

struct Owner_1415017A0
{
    char aPad0[0x58];
    int nKind;                      // 0x58
    char aPad5C[0x04];
    Table_1415017A0 tTable;         // 0x60
    char aPad61[0x27];
    _RTL_SRWLOCK tLock;             // 0x88
};

// 0x00000001415017A0
bool sub_00000001415017A0(Owner_1415017A0* pThis, void* pKey)
{
    Built_1415017A0 tBuilt = sub_000000014150F890(pKey, pThis->nKind);
    if (tBuilt.bOk)
    {
        AcquireSRWLockExclusive(&pThis->tLock);
        pThis->tTable.operator=(&tBuilt.tEntry);
        ReleaseSRWLockExclusive(&pThis->tLock);
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
        return true;
    }
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    return false;
}
