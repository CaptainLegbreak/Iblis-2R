struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct sub_0000000140C0D800_Entry
{
    char pad00[0x48];
    int nState;                             // 0x48
    char pad4C[4];
};

struct Vector_000000014011F6E0
{
    void sub_000000014011F5B0(unsigned long long nNewSize);   // 0x000000014011F5B0
    sub_0000000140C0D800_Entry* pData;      // 0x00
    unsigned long long nCount;              // 0x08
};

struct sub_0000000140C0D800_Owner
{
    char pad00[8];
    Vector_000000014011F6E0 tEntries;    // 0x08
    char pad18[0x160 - 0x18];
    unsigned long long nCurrent;            // 0x160
    char pad168[8];
    RTL_SRWLOCK tLock;                      // 0x170
};


// 0x0000000140C0D800
bool sub_0000000140C0D800(sub_0000000140C0D800_Owner* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tEntries.nCount == 0)
    {
        (&pOwner->tEntries)->sub_000000014011F5B0(4);
    }
    bool bResult = pOwner->tEntries.pData[pOwner->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return bResult;
}
