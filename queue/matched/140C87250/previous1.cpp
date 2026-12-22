struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C87250_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct sub_0000000140C87250_Array
{
    sub_0000000140C87250_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct sub_0000000140C87250_Object
{
    unsigned char aUnk000[0x8];
    sub_0000000140C87250_Array tEntries;    // 0x008
    unsigned char aUnk018[0x288];
    long long nCurrent;                     // 0x2A0
    unsigned char aUnk2A8[0x8];
    _RTL_SRWLOCK tLock;                     // 0x2B0
};

void sub_000000014006A5D0(sub_0000000140C87250_Array* pArray, int nCount);   // 0x000000014006A5D0

// 0x0000000140C87250
bool sub_0000000140C87250(sub_0000000140C87250_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        sub_000000014006A5D0(&pThis->tEntries, 10);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
