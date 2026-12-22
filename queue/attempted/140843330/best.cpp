struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Resource_14090D6F0
{
    void Release();   // 0x000000014090D6F0
};

// A counted reference that is empty once moved from.
struct Ref_140843330
{
    Resource_14090D6F0* p;                  // 0x00

    Ref_140843330(Ref_140843330&& t) : p(t.p) { t.p = nullptr; }
    __forceinline void Take2(Ref_140843330& t) { p = t.p; t.p = nullptr; }
    __forceinline void Take3(Ref_140843330* t) { p = t->p; t->p = nullptr; }
    __forceinline void Take(Ref_140843330& t) { Resource_14090D6F0* const pOld = t.p; p = pOld; t.p = nullptr; }
    __forceinline ~Ref_140843330()
    {
        if (p)
            p->Release();
    }
};

inline void* operator new(unsigned long long, void* p) { return p; }
__forceinline void MoveOne(Ref_140843330* pTo, Ref_140843330* pFrom) { pTo->Take(*pFrom); }
__forceinline void CopyMove(Ref_140843330* pFrom, Ref_140843330* pEnd, Ref_140843330* pTo) { for (; pFrom != pEnd; ++pTo, ++pFrom) pTo->Take(*pFrom); }

// non-original: the allocation goes through a hook, which keeps the function pointer in a register of its own.
typedef void* (__thiscall *AllocateFunction_140843330)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
__forceinline void* Allocate_140843330(unsigned long long nSize, unsigned long long nAlign)
{
    IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
    const AllocateFunction_140843330 pfnAllocate = (*(AllocateFunction_140843330**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, nAlign);
}

struct Pointer_140843330 { Ref_140843330* p; };
struct Count_140843330 { unsigned long long n; };
struct Range_140843330 { Ref_140843330* a; Ref_140843330* b; };
// An array of references. The top bit of the capacity says the storage belongs to someone else.
struct Array_140843330
{
    Ref_140843330* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;           // 0x10

    __forceinline bool IsOwned() const { return (long long)nCapacity >= 0; }
    __forceinline unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFULL; }
    Ref_140843330* begin() { return pData; }
    Ref_140843330* end() { return pData + nSize; }
    __forceinline void Free()
    {
        if (IsOwned())
        {
            Ref_140843330* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
    __forceinline void Append(Ref_140843330* pFrom, Ref_140843330* pEnd)
    {
        Count_140843330 tCount; tCount.n = pEnd - pFrom; unsigned long long& nCount = tCount.n;
        if (nCount > Capacity() || IsOwned())
        {
            pData = (Ref_140843330*)Allocate_140843330(nCount * sizeof(Ref_140843330), 16);
            nCapacity = nCount & 0x7FFFFFFFFFFFFFFFULL;
        }
        Ref_140843330* pTo = pData;
        for (; pFrom != pEnd; ++pTo, ++pFrom)
            pTo->Take(*pFrom);
        nSize = nCount;
    }

    __forceinline void Steal(Array_140843330& t)
    {
            nCapacity &= 0x7FFFFFFFFFFFFFFFULL;
            pData = t.pData;
            nSize = t.nSize;
            nCapacity = t.nCapacity & 0x7FFFFFFFFFFFFFFFULL;
            t.nCapacity &= 0x8000000000000000ULL;
            t.pData = nullptr;
            t.nSize = 0;
    }
    __forceinline void GiveTo(Array_140843330& o)
    {
        Ref_140843330* const pNew = pData;
        o.nCapacity &= 0x7FFFFFFFFFFFFFFFULL;
        o.pData = pNew;
        o.nSize = nSize;
        o.nCapacity = nCapacity & 0x7FFFFFFFFFFFFFFFULL;
        nCapacity &= 0x8000000000000000ULL;
        pData = nullptr;
        nSize = 0;
    }
    __forceinline void MoveInto(Array_140843330& o)
    {
        if (IsOwned())
            GiveTo(o);
        else
        {
            o.nSize = 0;
            o.Append(pData, pData + nSize);
        }
    }
    Array_140843330& operator=(Array_140843330&& t);   // 0x0000000140843330
};

__forceinline void MoveTo(Array_140843330* pTo, Array_140843330* pFrom)
{
    for (Ref_140843330 *p = pTo->pData, *pEnd = pTo->pData + pTo->nSize; p != pEnd; ++p)
        p->~Ref_140843330();
    pTo->Free();
    pFrom->MoveInto(*pTo);
}
// Takes the other array's contents: its storage where it owns that, its elements one by one otherwise.
// 0x0000000140843330
Array_140843330& Array_140843330::operator=(Array_140843330&& t)
{
    Array_140843330* pTo = this; Array_140843330* pFrom = &t;
    if (pTo != pFrom)
        MoveTo(pTo, pFrom);
    return *this;
}
