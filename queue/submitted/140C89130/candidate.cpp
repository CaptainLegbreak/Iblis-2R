struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct sub_0000000140C89130_Entry
{
    char pad00[0x48];
    int nState;                             // 0x48
    char pad4C[4];
};

struct sub_0000000140C89130_Array
{
    sub_0000000140C89130_Entry* pData;      // 0x00
    unsigned long long nCount;              // 0x08
};

struct sub_0000000140C89130_Owner
{
    char pad00[8];
    sub_0000000140C89130_Array tEntries;    // 0x08
    char pad18[0x160 - 0x18];
    unsigned long long nCurrent;            // 0x160
    char pad168[8];
    RTL_SRWLOCK tLock;                      // 0x170
};

void sub_00000001401449B0(sub_0000000140C89130_Array* pArray, unsigned long long nCount);   // 0x00000001401449B0

// 0x0000000140C89130
bool sub_0000000140C89130(sub_0000000140C89130_Owner* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    if (pOwner->tEntries.nCount == 0)
    {
        sub_00000001401449B0(&pOwner->tEntries, 4);
    }
    bool bResult = pOwner->tEntries.pData[pOwner->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return bResult;
}
