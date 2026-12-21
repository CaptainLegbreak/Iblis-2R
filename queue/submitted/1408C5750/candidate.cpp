// Copies a record: two packed coordinate pairs, a name, a weak reference made strong on copy, a label and five flags.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct String_140237810;
struct StringView_140237810;

String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810

struct RefCount_1408C5750
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1408C5750(RefCount_1408C5750* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Vec2_1408C5750
{
    float fX;                       // 0x00
    float fY;                       // 0x04
};

struct Pair_1408C5750
{
    Vec2_1408C5750 tXY;             // 0x00
    int nZ;                         // 0x08
};

struct Record_1408C5750
{
    Pair_1408C5750 tFirst;          // 0x00
    Pair_1408C5750 tSecond;         // 0x0C
    String_140035890 tName;         // 0x18
    char aUnknown40[0x90];          // 0x40
    int nKind;                      // 0xD0
    void* pObject;                  // 0xD8
    RefCount_1408C5750* pRep;       // 0xE0
    alignas(8) char aLabel[0x28];   // 0xE8
    char aPad110[0x30];             // 0x110
    bool bFlag0;                    // 0x140
    bool bFlag1;                    // 0x141
    bool bFlag2;                    // 0x142
    bool bFlag3;                    // 0x143
    bool bFlag4;                    // 0x144
};

// 0x00000001408C5750
Record_1408C5750* sub_00000001408C5750(Record_1408C5750* pThis, const Record_1408C5750* pOther)
{
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    sub_0000000140111C30(&pThis->tName, (const View_140111C30*)&pOther->tName);
    pThis->nKind = pOther->nKind;
    pThis->pObject = pOther->pObject;
    pThis->pRep = pOther->pRep;
    if (pThis->pRep && !IncrementIfNonZero_1408C5750(pThis->pRep))
    {
        pThis->pObject = nullptr;
    }
    sub_0000000140237810((String_140237810*)pThis->aLabel, (const StringView_140237810*)pOther->aLabel);
    pThis->bFlag0 = pOther->bFlag0;
    pThis->bFlag1 = pOther->bFlag1;
    pThis->bFlag2 = pOther->bFlag2;
    pThis->bFlag3 = pOther->bFlag3;
    pThis->bFlag4 = pOther->bFlag4;
    return pThis;
}
