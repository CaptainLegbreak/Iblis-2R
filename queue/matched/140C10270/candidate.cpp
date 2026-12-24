struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C10270_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct MessageVector_14049CA20
{
    void sub_000000014049CA20(unsigned long long nNewSize);   // 0x000000014049CA20
    sub_0000000140C10270_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct sub_0000000140C10270_Object
{
    unsigned char aUnk000[0x8];
    MessageVector_14049CA20 tEntries;    // 0x008
    unsigned char aUnk018[0x88];
    long long nCurrent;                     // 0xA0
    unsigned char aUnkPad[0x8];
    _RTL_SRWLOCK tLock;                     // 0xB0
};


// 0x0000000140C10270
bool sub_0000000140C10270(sub_0000000140C10270_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        (&pThis->tEntries)->sub_000000014049CA20(2);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
