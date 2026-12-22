// iblis: std:c++17
// Copies an array of entries that keeps up to two entries inline, plus the flag stored after it.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_1408C55B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct String_140237810;
struct StringView_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810

struct Quad_1408C55B0
{
    float aValues[4];
};

struct Entry_1408C55B0
{
    alignas(8) char aName[0x28];    // 0x000
    char aUnknown28[0x30];          // 0x028
    alignas(8) char aGroup[0x28];   // 0x058
    char aUnknown80[0x30];          // 0x080
    alignas(8) char aLabel[0x28];   // 0x0B0
    char aUnknownD8[0x30];          // 0x0D8
    Quad_1408C55B0 tQuad;           // 0x108
    int nValue0;                    // 0x118
    int nValue1;                    // 0x11C
    int nValue2;                    // 0x120
    bool bFlag0;                    // 0x124
    bool bFlag1;                    // 0x125
    bool bFlag2;                    // 0x126
    int nValue3;                    // 0x128
    int nValue4;                    // 0x12C
    int nValue5;                    // 0x130
};

inline void CopyEntry_1408C55B0(Entry_1408C55B0* pThis, const Entry_1408C55B0* pOther)
{
    sub_0000000140237810((String_140237810*)pThis->aName, (const StringView_140237810*)pOther->aName);
    sub_0000000140237810((String_140237810*)pThis->aGroup, (const StringView_140237810*)pOther->aGroup);
    sub_0000000140237810((String_140237810*)pThis->aLabel, (const StringView_140237810*)pOther->aLabel);
    pThis->tQuad = pOther->tQuad;
    pThis->nValue0 = pOther->nValue0;
    pThis->nValue1 = pOther->nValue1;
    pThis->nValue2 = pOther->nValue2;
    pThis->bFlag0 = pOther->bFlag0;
    pThis->bFlag1 = pOther->bFlag1;
    pThis->bFlag2 = pOther->bFlag2;
    pThis->nValue3 = pOther->nValue3;
    pThis->nValue4 = pOther->nValue4;
    pThis->nValue5 = pOther->nValue5;
}

struct List_1408C55B0
{
    Entry_1408C55B0* pData;                         // 0x000
    unsigned long long nSize;                       // 0x008
    unsigned long long nCapacity;                   // 0x010  top bit: pData is the inline buffer
    Entry_1408C55B0 aInline[2];                     // 0x018
    bool bFlag;                                     // 0x288
};

// 0x00000001408C55B0
void sub_00000001408C55B0(void* pAllocator, List_1408C55B0* pThis, const List_1408C55B0* pOther)
{
    pThis->nSize = 0;
    Entry_1408C55B0* pDest = pThis->pData = pThis->aInline;
    pThis->nCapacity = 0x8000000000000002ull;
    const Entry_1408C55B0* pLast = pOther->pData + pOther->nSize;
    // non-original: uses that leave no code; they only weigh the values for the register allocator
    { void* bUse; if (pOther) bUse = 0; else bUse = (void*)(pOther); if (bUse) { _ReadWriteBarrier(); } }
    const Entry_1408C55B0* pFirst = pOther->pData;
    // non-original: uses that leave no code; they only weigh the values for the register allocator
    { bool bUse = false; if (pThis->nSize) bUse = (pLast) != 0; if (bUse) { if (pThis->nCapacity) { _ReadWriteBarrier(); } { bool bUse = false; if (pOther->pData) bUse = (pThis) != 0; if (bUse) { if (pThis->nCapacity) { _ReadWriteBarrier(); } _ReadWriteBarrier(); } }  if (pThis->nCapacity) { _ReadWriteBarrier(); } } { bool bUse = false; if (pLast) bUse = (bUse) != 0; if (bUse) { _ReadWriteBarrier(); } } }
    unsigned long long nCount = pLast - pFirst;
    if (nCount != 0)
    {
        if (nCount > 2)
        {
            Allocator_1408C55B0* pMemory = reinterpret_cast<Allocator_1408C55B0*>(sub_0000000140BB4BD0());
            pDest = pThis->pData = static_cast<Entry_1408C55B0*>(pMemory->Allocate(nCount * sizeof(Entry_1408C55B0), 16));
            pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
        }
        Entry_1408C55B0* pOut = pDest;
        { const Entry_1408C55B0* pIn = pFirst; if ( pIn != pLast) do
        {
            CopyEntry_1408C55B0(pOut, pIn);
            ++pOut;
             ++pIn;
        } while ( pIn != pLast); }
        pThis->nSize = nCount;
    }
    pThis->bFlag = pOther->bFlag;
}
