struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct sub_0000000140C86E30_Entry
{
    char pad00[0x40];
    int nState;                             // 0x40
    char pad44[4];
};

struct MessageVector_14006A1A0
{
    void Resize(unsigned long long nNewSize);   // 0x000000014006A1A0
    sub_0000000140C86E30_Entry* pData;      // 0x00
    unsigned long long nCount;              // 0x08
};

struct sub_0000000140C86E30_Owner
{
    char pad00[8];
    MessageVector_14006A1A0 tEntries;    // 0x08
    char pad18[0x2F0 - 0x18];
    unsigned long long nCurrent;            // 0x2F0
    char pad2F8[8];
    RTL_SRWLOCK tLock;                      // 0x300
};


// 0x0000000140C86E30
bool sub_0000000140C86E30(sub_0000000140C86E30_Owner* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tEntries.nCount == 0)
    {
        (&pOwner->tEntries)->Resize(10);
    }
    bool bResult = pOwner->tEntries.pData[pOwner->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return bResult;
}
