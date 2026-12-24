// Copies a record: two packed coordinate pairs, a name, a weak reference made strong on copy, a label and five flags.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_1400F2880
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct String_1401F2B60;
struct StringView_1401F2B60;

String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60

struct RefCount_140854250
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140854250(RefCount_140854250* pRep)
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

struct Vec2_140854250
{
    float fX;                       // 0x00
    float fY;                       // 0x04
};

struct Pair_140854250
{
    Vec2_140854250 tXY;             // 0x00
    int nZ;                         // 0x08
};

struct Record_140854250
{
    Pair_140854250 tFirst;          // 0x00
    Pair_140854250 tSecond;         // 0x0C
    String_1400357E0 tName;         // 0x18
    char aUnknown40[0x90];          // 0x40
    int nKind;                      // 0xD0
    void* pObject;                  // 0xD8
    RefCount_140854250* pRep;       // 0xE0
    alignas(8) char aLabel[0x28];   // 0xE8
    char aPad110[0x30];             // 0x110
    bool bFlag0;                    // 0x140
    bool bFlag1;                    // 0x141
    bool bFlag2;                    // 0x142
    bool bFlag3;                    // 0x143
    bool bFlag4;                    // 0x144
};

// 0x0000000140854250
Record_140854250* sub_0000000140854250(Record_140854250* pThis, const Record_140854250* pOther)
{
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    sub_00000001400F2880(&pThis->tName, (const View_1400F2880*)&pOther->tName);
    pThis->nKind = pOther->nKind;
    pThis->pObject = pOther->pObject;
    pThis->pRep = pOther->pRep;
    if (pThis->pRep && !IncrementIfNonZero_140854250(pThis->pRep))
    {
        pThis->pObject = nullptr;
    }
    sub_00000001401F2B60((String_1401F2B60*)pThis->aLabel, (const StringView_1401F2B60*)pOther->aLabel);
    pThis->bFlag0 = pOther->bFlag0;
    pThis->bFlag1 = pOther->bFlag1;
    pThis->bFlag2 = pOther->bFlag2;
    pThis->bFlag3 = pOther->bFlag3;
    pThis->bFlag4 = pOther->bFlag4;
    return pThis;
}
