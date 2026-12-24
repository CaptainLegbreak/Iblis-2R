// iblis: std:c++17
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[20];               // 0x18
};


struct RefCount_140080350
{
    void** pVtbl;
    long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140080350(RefCount_140080350* pRep)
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
struct Handle_140888FB0
{
    void* pObject;                  // 0x00
    RefCount_140080350* pRep;       // 0x08

    Handle_140888FB0(const Handle_140888FB0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !IncrementIfNonZero_140080350(pRep))
            pObject = nullptr;
    }
};

template <class T>
inline T* CopyHandles_140888FB0(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

struct HandleArray_140888FB0
{
    Handle_140888FB0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[4 * sizeof(Handle_140888FB0)];   // 0x18
    void Assign(const Handle_140888FB0* pFirst, const Handle_140888FB0* pLast)
    {
        const unsigned long long nNew = pLast - pFirst;
        if (nNew)
        {
            if (nNew > 4)
            {
                pData = (Handle_140888FB0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Handle_140888FB0), 16);
                nCapacity = nNew;
                bNotOwned = 0;
            }
            CopyHandles_140888FB0(pFirst, pLast, pData);
            nCount = nNew;
        }
    }
};

struct Record_140888FB0
{
    int n00;                        // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
    String_1400357E0 sName;         // 0x10
    HandleArray_140888FB0 aHandles; // 0x40
};

// 0x0000000140888FB0
Record_140888FB0* sub_0000000140888FB0(Record_140888FB0* pThis, const Record_140888FB0* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->n04 = pOther->n04;
    pThis->n08 = pOther->n08;

    String_1400357E0* pName = &pThis->sName;
    pName->pData = pName->aBuffer;
    pName->nSize = 0;
    pName->nCapacity = 0x800000000000000F;
    pName->pData[0] = 0;
    const char* pText = pOther->sName.pData;
    unsigned long long nLength = pOther->sName.nSize;
    pName->nCapacity = 0x8000000000000013;
    pName->reserve(nLength);
    if (nLength != 0)
        memcpy(pName->pData, pText, nLength);
    pName->pData[nLength] = 0;
    pName->nSize = nLength;

    HandleArray_140888FB0* pArray = &pThis->aHandles;
    pArray->nCapacity = 4;
    pArray->bNotOwned = 1;
    pArray->nCount = 0;
    pArray->pData = (Handle_140888FB0*)pArray->aBuffer;
    pArray->Assign(pOther->aHandles.pData, pOther->aHandles.pData + pOther->aHandles.nCount);
    return pThis;
}
