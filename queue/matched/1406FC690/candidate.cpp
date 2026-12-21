// Copies a record into place: an id, two names, two labels, a 4x4 block, two weak references made strong on copy
// and a flag.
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

struct RefCount_1406FC690
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1406FC690(RefCount_1406FC690* pRep)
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

struct Block_1406FC690
{
    float aValues[16];
};

struct Weak_1406FC690
{
    void* pObject;
    RefCount_1406FC690* pRep;
};

inline void CopyWeak_1406FC690(Weak_1406FC690* pThis, const Weak_1406FC690* pOther)
{
    pThis->pObject = pOther->pObject;
    pThis->pRep = pOther->pRep;
    if (pThis->pRep && !IncrementIfNonZero_1406FC690(pThis->pRep))
    {
        pThis->pObject = nullptr;
    }
}

struct Record_1406FC690
{
    unsigned long long nId;         // 0x000
    String_140035890 tName;         // 0x008
    char aUnknown30[0x90];          // 0x030
    alignas(8) char aLabelA[0x28];  // 0x0C0
    char aUnknownE8[0x30];          // 0x0E8
    alignas(8) char aLabelB[0x28];  // 0x118
    char aUnknown140[0x30];         // 0x140
    Block_1406FC690 tBlock;         // 0x170
    String_140035890 tPath;         // 0x1B0
    char aUnknown1D8[0x90];         // 0x1D8
    Weak_1406FC690 tFirst;          // 0x268
    Weak_1406FC690 tSecond;         // 0x278
    bool bFlag;                     // 0x288
};

// 0x00000001406FC690
void sub_00000001406FC690(void* pAllocator, Record_1406FC690* pThis, const Record_1406FC690* pOther)
{
    pThis->nId = pOther->nId;
    sub_0000000140111C30(&pThis->tName, (const View_140111C30*)&pOther->tName);
    sub_0000000140237810((String_140237810*)pThis->aLabelA, (const StringView_140237810*)pOther->aLabelA);
    sub_0000000140237810((String_140237810*)pThis->aLabelB, (const StringView_140237810*)pOther->aLabelB);
    pThis->tBlock = pOther->tBlock;
    sub_0000000140111C30(&pThis->tPath, (const View_140111C30*)&pOther->tPath);
    CopyWeak_1406FC690(&pThis->tFirst, &pOther->tFirst);
    CopyWeak_1406FC690(&pThis->tSecond, &pOther->tSecond);
    pThis->bFlag = pOther->bFlag;
}
