// Builds an entry for the given key; when that succeeds, adds it to the table under the lock. Returns whether it was added.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
int sub_000000014144F570();   // 0x000000014144F570

struct Entry_141473160
{
    void* apData[5];
    ~Entry_141473160();   // 0x0000000141472430
};

struct Built_141473160
{
    bool bOk;                       // 0x00
    Entry_141473160 tEntry;         // 0x08
};

Built_141473160 sub_0000000141481250(void* pKey, int nKind);   // 0x0000000141481250

struct Table_141473160
{
    void operator=(Entry_141473160* pEntry);   // 0x0000000141472510
};

struct Owner_141473160
{
    char aPad0[0x58];
    int nKind;                      // 0x58
    char aPad5C[0x04];
    Table_141473160 tTable;         // 0x60
    char aPad61[0x27];
    _RTL_SRWLOCK tLock;             // 0x88
};

// 0x0000000141473160
bool sub_0000000141473160(Owner_141473160* pThis, void* pKey)
{
    Built_141473160 tBuilt = sub_0000000141481250(pKey, pThis->nKind);
    if (tBuilt.bOk)
    {
        AcquireSRWLockExclusive(&pThis->tLock);
        pThis->tTable.operator=(&tBuilt.tEntry);
        ReleaseSRWLockExclusive(&pThis->tLock);
        if (sub_000000014144F570())
            sub_000000014144F570();
        return true;
    }
    if (sub_000000014144F570())
        sub_000000014144F570();
    return false;
}
