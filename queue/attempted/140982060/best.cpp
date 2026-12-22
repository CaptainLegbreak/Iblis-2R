// Opens a gap of n slots at pPos in an array of owning pointers (moving the elements after it up, growing the
// storage when it is full) and returns the gap: its first slot, the end of the part that still holds moved-from
// elements, and its end.
#include <new>

struct GlobalAllocator_140981BF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Object_140981BF0;
void sub_000000014098D5A0(void* pObject);   // 0x000000014098D5A0

// An owning pointer: moving it leaves null behind.
struct Owned_140982060
{
    Object_140981BF0* pObject;

    Owned_140982060(Owned_140982060&& t) : pObject(t.pObject) { t.pObject = nullptr; }
    Owned_140982060& operator=(Owned_140982060&& t)
    {
        if (pObject)
            sub_000000014098D5A0(pObject);
        pObject = t.pObject;
        t.pObject = nullptr;
        return *this;
    }
    ~Owned_140982060()
    {
        if (pObject)
            sub_000000014098D5A0(pObject);
    }
};

struct Gap_140982060
{
    Owned_140982060* pFirst;                // 0x00
    Owned_140982060* pUnused;               // 0x08: from here on the slots hold nothing
    Owned_140982060* pLast;                 // 0x10
};

inline Owned_140982060* MoveConstruct_140982060(Owned_140982060* pFirst, Owned_140982060* pLast, Owned_140982060* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Owned_140982060(static_cast<Owned_140982060&&>(*pFirst));
    return pDest;
}

struct OwnedArray_140982060
{
    Owned_140982060* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140982060 MakeGap(Owned_140982060* pPos, unsigned long long nCount);
};

// 0x0000000140982060
Gap_140982060 OwnedArray_140982060::MakeGap(Owned_140982060* pPos, unsigned long long nCount)
{
    const unsigned long long nOld = nSize;
    const unsigned long long nIndex = pPos - pData;
    nSize = nOld + nCount;
    if (nOld + nCount <= nCapacity)
    {
        Owned_140982060* pEnd = pData + nOld;
        Owned_140982060* pUnused;
        Owned_140982060* pLast;
        if (nIndex + nCount < nOld)
        {
            MoveConstruct_140982060(pData + (nOld - nCount), pEnd, pEnd);
            Owned_140982060* pSource = pData + (nOld - nCount);
            Owned_140982060* pDest = pData + nOld;
            while (pSource != pPos)
                *--pDest = static_cast<Owned_140982060&&>(*--pSource);
            pLast = pPos + nCount;
            pUnused = pLast;
        }
        else
        {
            MoveConstruct_140982060(pPos, pEnd, pData + (nIndex + nCount));
            pUnused = pData + nOld;
            pLast = pData + (nIndex + nCount);
        }
        return { pPos, pUnused, pLast };
    }
    unsigned long long nNew = nCapacity + (nCapacity >> 1);
    if (nNew < nOld + nCount)
        nNew = nOld + nCount;
    unsigned long long& nRaw = *(unsigned long long*)((char*)this + 0x10);
    nRaw = nRaw ^ ((nRaw ^ nNew) & 0x7FFFFFFFFFFFFFFFull);
    const unsigned long long nBytes = nNew * sizeof(Owned_140982060);
    Owned_140982060* pNew = !nBytes ? nullptr : (Owned_140982060*)reinterpret_cast<GlobalAllocator_140981BF0*>(&g_0000000141D0CEA0)->Allocate(nBytes, 8);
    Owned_140982060* pGap = MoveConstruct_140982060(pData, pPos, pNew);
    Owned_140982060* pGapEnd = pGap + nCount;
    MoveConstruct_140982060(pPos, pData + nOld, pGapEnd);
    for (Owned_140982060* p = pData, *pEnd = pData + nOld; p != pEnd; ++p)
        p->~Owned_140982060();
    if (!bNotOwned && pData)
        reinterpret_cast<GlobalAllocator_140981BF0*>(&g_0000000141D0CEA0)->Free(pData);
    pData = pNew;
    bNotOwned = 0;
    return { pGap, pGap, pGapEnd };
}
