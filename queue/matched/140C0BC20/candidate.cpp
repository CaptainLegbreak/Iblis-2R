struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C0BC20_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct MessageVector_1400653A0
{
    void sub_00000001400653A0(unsigned long long nNewSize);   // 0x00000001400653A0
    sub_0000000140C0BC20_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct sub_0000000140C0BC20_Object
{
    unsigned char aUnk000[0x8];
    MessageVector_1400653A0 tEntries;    // 0x008
    unsigned char aUnk018[0x288];
    long long nCurrent;                     // 0x2A0
    unsigned char aUnkPad[0x8];
    _RTL_SRWLOCK tLock;                     // 0x2B0
};


// 0x0000000140C0BC20
bool sub_0000000140C0BC20(sub_0000000140C0BC20_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        (&pThis->tEntries)->sub_00000001400653A0(10);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
