#include <intrin.h>
#include <new>

struct Vec2_1404CAE30
{
    float x;
    float y;
};

struct IAllocator_415AEB00;
struct AllocatorVtbl_1404CAE30
{
    void* slots[1];
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);   // 0x08
    void* slots10[2];
    void (*Free)(IAllocator_415AEB00*, void*);                                         // 0x20
};
struct IAllocator_415AEB00 { AllocatorVtbl_1404CAE30* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1404CAE30
{
    virtual void Slot0() = 0;
    virtual void Slot8() = 0;
    virtual void Destroy() = 0;      // 0x10
    virtual void DeleteThis() = 0;   // 0x18
    long nUses;                      // 0x08
    long nWeaks;                     // 0x0c

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

struct SharedPtr_1404CAE30
{
    void* pObject;                   // 0x00
    RefCount_1404CAE30* pRef;        // 0x08

    SharedPtr_1404CAE30(SharedPtr_1404CAE30&& other) : pObject(other.pObject), pRef(other.pRef)
    {
        other.pObject = nullptr;
        other.pRef = nullptr;
    }
    ~SharedPtr_1404CAE30()
    {
        if (pRef)
            pRef->Release();
    }
};

struct Element_1404CAE30
{
    void* pKey;                      // 0x00
    SharedPtr_1404CAE30 spObject;    // 0x08
    Vec2_1404CAE30 vValue;           // 0x18
    int nA;                          // 0x20
    int nB;                          // 0x24
    int nC;                          // 0x28
    int nD;                          // 0x2c

    Element_1404CAE30(Element_1404CAE30&& other)
        : pKey(other.pKey), spObject((SharedPtr_1404CAE30&&)other.spObject), vValue(other.vValue),
          nA(other.nA), nB(other.nB), nC(other.nC), nD(other.nD)
    {
    }
};

struct Array_1404CAE30
{
    Element_1404CAE30* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

// Reserves room for at least nRequired 0x30-byte entries (growing by half), moves the entries over, releases the
// old entries' shared references and frees the old block if the array owned it.
// 0x00000001404CAE30
void sub_00000001404CAE30(Array_1404CAE30* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pThis->nCapacity = nCapacity;
        IAllocator_415AEB00* pAlloc = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAlloc->pVtbl->Allocate;
        Element_1404CAE30* pNew = (Element_1404CAE30*)pfnAlloc(pAlloc, nCapacity * sizeof(Element_1404CAE30), 16);
        Element_1404CAE30* pDest = pNew;
        for (Element_1404CAE30* pSrc = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pSrc != pEnd; ++pSrc, ++pDest)
            new (pDest) Element_1404CAE30((Element_1404CAE30&&)*pSrc);
        Element_1404CAE30* pEnd = pThis->pData + pThis->nCount;
        for (Element_1404CAE30* p = pThis->pData; p != pEnd; ++p)
            p->~Element_1404CAE30();
        if (!pThis->bNotOwned)
        {
            Element_1404CAE30* pOld = pThis->pData;
            IAllocator_415AEB00* pFreeAlloc = sub_0000000140B3AC60();
            pFreeAlloc->pVtbl->Free(pFreeAlloc, pOld);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
    }
}
