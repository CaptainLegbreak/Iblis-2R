struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Guard_140B62170
{
    _RTL_SRWLOCK& tLock;
    explicit Guard_140B62170(_RTL_SRWLOCK& p) : tLock(p) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140B62170() { ReleaseSRWLockExclusive(&tLock); }
    void Lock() { AcquireSRWLockExclusive(&tLock); }
    void Unlock() { ReleaseSRWLockExclusive(&tLock); }
};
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

    Entry_140B62170* At(unsigned int i) { return &pEntries[i]; }
    Entry_140B62170* Find(const void* pKey)
    {
        Entry_140B62170* pFound = nullptr;
        Guard_140B62170 tGuard(tLock);
        for (unsigned int i = 0; i < nEntries; ++i)
            if (At(i)->pKey == pKey)
                {
                    pFound = At(i);
                    break;
                }
        return pFound;
    }
};

struct Files_140B75820
{
    __declspec(noalias) unsigned char sub_0000000140B75820(unsigned long long nId, unsigned int* pTransferred);   // 0x0000000140B75820
};

struct Manager_140B62170
{
    char unk0x00[0x18];
    Files_140B75820* pSource;               // 0x18
    char unk0x20[0x30 - 0x20];
    Table_140B62170* pTable;                // 0x30
};

unsigned char sub_0000000140B61DB0(Manager_140B62170* pThis, Entry_140B62170* pEntry, int nValue, unsigned char nState);   // 0x0000000140B61DB0

// The parameter is a small class of its own: that decides which register it is kept in.
struct Key_140B62170
{
    void* pKey;
    Key_140B62170(void* pKeyIn) : pKey(pKeyIn) {}
};

// Looks the key up in the source, finds its entry in the table under the table's lock and hands both on (state 6 is
// passed as 0).
// 0x0000000140B62170
unsigned char sub_0000000140B62170(Manager_140B62170* pThis, void* pUnused, Key_140B62170 tKey)
{
    unsigned int nValue;
    unsigned char nState = pThis->pSource->sub_0000000140B75820((unsigned long long)tKey.pKey, &nValue);
    if (nState == 6)
        nState = 0;
    Entry_140B62170* const pEntry = pThis->pTable->Find(tKey.pKey);
    return sub_0000000140B61DB0(pThis, pEntry, nValue, nState);
}
