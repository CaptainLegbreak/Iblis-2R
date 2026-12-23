struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C87550_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct MessageVector_14006A9D0
{
    void sub_000000014006A9D0(unsigned long long nNewSize);   // 0x000000014006A9D0
    sub_0000000140C87550_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct sub_0000000140C87550_Object
{
    unsigned char aUnk000[0x8];
    MessageVector_14006A9D0 tEntries;    // 0x008
    unsigned char aUnk018[0x288];
    long long nCurrent;                     // 0x2A0
    unsigned char aUnkPad[0x8];
    _RTL_SRWLOCK tLock;                     // 0x2B0
};


// 0x0000000140C87550
bool sub_0000000140C87550(sub_0000000140C87550_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        (&pThis->tEntries)->sub_000000014006A9D0(10);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
