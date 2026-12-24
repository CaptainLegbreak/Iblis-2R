struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Guard_140AE8210
{
    _RTL_SRWLOCK& tLock;
    explicit Guard_140AE8210(_RTL_SRWLOCK& p) : tLock(p) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140AE8210() { ReleaseSRWLockExclusive(&tLock); }
    void Lock() { AcquireSRWLockExclusive(&tLock); }
    void Unlock() { ReleaseSRWLockExclusive(&tLock); }
};
struct Entry_140AE8210
{
    char unk0x00[0x30];
    void* pKey;                             // 0x30
    char unk0x38[0x70 - 0x38];
};

struct Table_140AE8210
{
    char unk0x00[0x08];
    unsigned int nEntries;                  // 0x08
    char unk0x0C[0x10 - 0x0C];
    _RTL_SRWLOCK tLock;                     // 0x10
    char unk0x18[0x28 - 0x18];
    Entry_140AE8210* pEntries;              // 0x28

    Entry_140AE8210* At(unsigned int i) { return &pEntries[i]; }
    Entry_140AE8210* Find(const void* pKey)
    {
        Entry_140AE8210* pFound = nullptr;
        Guard_140AE8210 tGuard(tLock);
        for (unsigned int i = 0; i < nEntries; ++i)
            if (At(i)->pKey == pKey)
                {
                    pFound = At(i);
                    break;
                }
        return pFound;
    }
};

struct Files_140AFB8B0
{
    __declspec(noalias) unsigned char sub_0000000140AFB8B0(unsigned long long nId, unsigned int* pTransferred);   // 0x0000000140AFB8B0
};

struct Manager_140AE8210
{
    char unk0x00[0x18];
    Files_140AFB8B0* pSource;               // 0x18
    char unk0x20[0x30 - 0x20];
    Table_140AE8210* pTable;                // 0x30
};

unsigned char sub_0000000140AE7E50(Manager_140AE8210* pThis, Entry_140AE8210* pEntry, int nValue, unsigned char nState);   // 0x0000000140AE7E50

// The parameter is a small class of its own: that decides which register it is kept in.
struct Key_140AE8210
{
    void* pKey;
    Key_140AE8210(void* pKeyIn) : pKey(pKeyIn) {}
};

// Looks the key up in the source, finds its entry in the table under the table's lock and hands both on (state 6 is
// passed as 0).
// 0x0000000140AE8210
unsigned char sub_0000000140AE8210(Manager_140AE8210* pThis, void* pUnused, Key_140AE8210 tKey)
{
    unsigned int nValue;
    unsigned char nState = pThis->pSource->sub_0000000140AFB8B0((unsigned long long)tKey.pKey, &nValue);
    if (nState == 6)
        nState = 0;
    Entry_140AE8210* const pEntry = pThis->pTable->Find(tKey.pKey);
    return sub_0000000140AE7E50(pThis, pEntry, nValue, nState);
}
