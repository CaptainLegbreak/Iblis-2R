struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140C8BBA0_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct sub_0000000140C8BBA0_Array
{
    sub_0000000140C8BBA0_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct sub_0000000140C8BBA0_Object
{
    unsigned char aUnk000[0x8];
    sub_0000000140C8BBA0_Array tEntries;    // 0x008
    unsigned char aUnk018[0x88];
    long long nCurrent;                     // 0xA0
    unsigned char aUnkPad[0x8];
    _RTL_SRWLOCK tLock;                     // 0xB0
};

void sub_00000001404E9300(sub_0000000140C8BBA0_Array* pArray, int nCount);   // 0x00000001404E9300

// 0x0000000140C8BBA0
bool sub_0000000140C8BBA0(sub_0000000140C8BBA0_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        sub_00000001404E9300(&pThis->tEntries, 2);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
