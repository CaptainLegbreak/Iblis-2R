// Copy constructor of a record: three ints, a short string and a small array (four in place) of weak handles, each
// copied as a strong reference when its object is still alive.
#include <new>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14057C5C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[20];               // 0x18
};

void sub_000000014005CEC0(String_14057C5C0* pString, unsigned long long nLength);   // 0x000000014005CEC0
// iblis: differs this string type has a 20-byte local buffer, so the reserve call takes it by its own type

struct RefCount_140090FE0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140090FE0(RefCount_140090FE0* pRep)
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

// A weak reference, made strong on copy.
struct Handle_1408FA3A0
{
    void* pObject;                  // 0x00
    RefCount_140090FE0* pRep;       // 0x08

    Handle_1408FA3A0(const Handle_1408FA3A0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !IncrementIfNonZero_140090FE0(pRep))
            pObject = nullptr;
    }
};

struct HandleArray_1408FA3A0
{
    Handle_1408FA3A0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[4 * sizeof(Handle_1408FA3A0)];   // 0x18
};

struct Record_1408FA3A0
{
    int n00;                        // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
    String_14057C5C0 sName;         // 0x10
    HandleArray_1408FA3A0 aHandles; // 0x40
};

// 0x00000001408FA3A0
Record_1408FA3A0* sub_00000001408FA3A0(Record_1408FA3A0* pThis, const Record_1408FA3A0* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->n04 = pOther->n04;
    pThis->n08 = pOther->n08;

    String_14057C5C0* pName = &pThis->sName;
    pName->pData = pName->aBuffer;
    pName->nSize = 0;
    pName->nCapacity = 0x800000000000000F;
    pName->pData[0] = 0;
    const char* pText = pOther->sName.pData;
    unsigned long long nLength = pOther->sName.nSize;
    pName->nCapacity = 0x8000000000000013;
    sub_000000014005CEC0(pName, nLength);
    if (nLength != 0)
        memcpy(pName->pData, pText, nLength);
    pName->pData[nLength] = 0;
    pName->nSize = nLength;

    HandleArray_1408FA3A0* pArray = &pThis->aHandles;
    pArray->nCapacity = 4;
    pArray->bNotOwned = 1;
    pArray->nCount = 0;
    pArray->pData = (Handle_1408FA3A0*)pArray->aBuffer;
    const Handle_1408FA3A0* pFirst = pOther->aHandles.pData;
    const Handle_1408FA3A0* pLast = pFirst + pOther->aHandles.nCount;
    unsigned long long nCount = pLast - pFirst;
    if (nCount)
    {
        if (nCount > 4)
        {
            pArray->pData = (Handle_1408FA3A0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Handle_1408FA3A0), 16);
            pArray->nCapacity = nCount;
            pArray->bNotOwned = 0;
        }
        Handle_1408FA3A0* pOut = pArray->pData;
        for (; pFirst != pLast; ++pFirst)
            new (&pOut[pFirst - pOther->aHandles.pData]) Handle_1408FA3A0(*pFirst);
        pArray->nCount = nCount;
    }
    return pThis;
}
