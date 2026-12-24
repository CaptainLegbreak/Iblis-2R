// Copies a record into place: an id, two names, two labels, a 4x4 block, two weak references made strong on copy
// and a flag.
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

struct RefCount_14068CA60
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_14068CA60(RefCount_14068CA60* pRep)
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

struct Block_14068CA60
{
    float aValues[16];
};

struct Weak_14068CA60
{
    void* pObject;
    RefCount_14068CA60* pRep;
};

inline void CopyWeak_14068CA60(Weak_14068CA60* pThis, const Weak_14068CA60* pOther)
{
    pThis->pObject = pOther->pObject;
    pThis->pRep = pOther->pRep;
    if (pThis->pRep && !IncrementIfNonZero_14068CA60(pThis->pRep))
    {
        pThis->pObject = nullptr;
    }
}

struct Record_14068CA60
{
    unsigned long long nId;         // 0x000
    String_1400357E0 tName;         // 0x008
    char aUnknown30[0x90];          // 0x030
    alignas(8) char aLabelA[0x28];  // 0x0C0
    char aUnknownE8[0x30];          // 0x0E8
    alignas(8) char aLabelB[0x28];  // 0x118
    char aUnknown140[0x30];         // 0x140
    Block_14068CA60 tBlock;         // 0x170
    String_1400357E0 tPath;         // 0x1B0
    char aUnknown1D8[0x90];         // 0x1D8
    Weak_14068CA60 tFirst;          // 0x268
    Weak_14068CA60 tSecond;         // 0x278
    bool bFlag;                     // 0x288
};

// 0x000000014068CA60
void sub_000000014068CA60(void* pAllocator, Record_14068CA60* pThis, const Record_14068CA60* pOther)
{
    pThis->nId = pOther->nId;
    sub_00000001400F2880(&pThis->tName, (const View_1400F2880*)&pOther->tName);
    sub_00000001401F2B60((String_1401F2B60*)pThis->aLabelA, (const StringView_1401F2B60*)pOther->aLabelA);
    sub_00000001401F2B60((String_1401F2B60*)pThis->aLabelB, (const StringView_1401F2B60*)pOther->aLabelB);
    pThis->tBlock = pOther->tBlock;
    sub_00000001400F2880(&pThis->tPath, (const View_1400F2880*)&pOther->tPath);
    CopyWeak_14068CA60(&pThis->tFirst, &pOther->tFirst);
    CopyWeak_14068CA60(&pThis->tSecond, &pOther->tSecond);
    pThis->bFlag = pOther->bFlag;
}
