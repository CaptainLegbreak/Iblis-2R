struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C87C50_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct sub_0000000140C87C50_Array
{
    sub_0000000140C87C50_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct sub_0000000140C87C50_Object
{
    unsigned char aUnk000[0x8];
    sub_0000000140C87C50_Array tEntries;    // 0x008
    unsigned char aUnk018[0x208];
    long long nCurrent;                     // 0x220
    unsigned char aUnkPad[0x8];
    _RTL_SRWLOCK tLock;                     // 0x230
};

void sub_0000000140104940(sub_0000000140C87C50_Array* pArray, int nCount);   // 0x0000000140104940

// 0x0000000140C87C50
bool sub_0000000140C87C50(sub_0000000140C87C50_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        sub_0000000140104940(&pThis->tEntries, 8);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
