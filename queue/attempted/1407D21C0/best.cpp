struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Resource_14089C0D0
{
    void Release();   // 0x000000014089C0D0
};

// A counted reference that is empty once moved from.
struct Ref_1407D21C0
{
    Resource_14089C0D0* p;                  // 0x00

    Ref_1407D21C0(Ref_1407D21C0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline void Take2(Ref_1407D21C0& t) { p = t.p; t.p = nullptr; }
    __forceinline void Take3(Ref_1407D21C0* t) { p = t->p; t->p = nullptr; }
    __forceinline void Take(Ref_1407D21C0& t) { Resource_14089C0D0* const pOld = t.p; p = pOld; t.p = nullptr; }
    __forceinline ~Ref_1407D21C0()
    {
        if (p)
            p->Release();
    }
};

inline void* operator new(unsigned long long, void* p) { return p; }
__forceinline void MoveOne(Ref_1407D21C0* pTo, Ref_1407D21C0* pFrom) { pTo->Take(*pFrom); }
__forceinline void CopyMove(Ref_1407D21C0* pFrom, Ref_1407D21C0* pEnd, Ref_1407D21C0* pTo) { for (; pFrom != pEnd; ++pTo, ++pFrom) pTo->Take(*pFrom); }

// non-original: the allocation goes through a hook, which keeps the function pointer in a register of its own.
typedef void* (__thiscall *AllocateFunction_1407D21C0)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
__forceinline void* Allocate_1407D21C0(unsigned long long nSize, unsigned long long nAlign)
{
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_1407D21C0 pfnAllocate = (*(AllocateFunction_1407D21C0**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, nAlign);
}

struct Pointer_1407D21C0 { Ref_1407D21C0* p; };
struct Count_1407D21C0 { unsigned long long n; };
struct Range_1407D21C0 { Ref_1407D21C0* a; Ref_1407D21C0* b; };
// An array of references. The top bit of the capacity says the storage belongs to someone else.
struct Array_1407D21C0
{
    Ref_1407D21C0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;           // 0x10

    __forceinline bool IsOwned() const { return (long long)nCapacity >= 0; }
    __forceinline unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFULL; }
    Ref_1407D21C0* begin() { return pData; }
    Ref_1407D21C0* end() { return pData + nSize; }
    __forceinline void Free()
    {
        if (IsOwned())
        {
            Ref_1407D21C0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
    __forceinline void Append(Ref_1407D21C0* pFrom, Ref_1407D21C0* pEnd)
    {
        Count_1407D21C0 tCount; tCount.n = pEnd - pFrom; unsigned long long& nCount = tCount.n;
        if (nCount > Capacity() || IsOwned())
        {
            pData = (Ref_1407D21C0*)Allocate_1407D21C0(nCount * sizeof(Ref_1407D21C0), 16);
            nCapacity = nCount & 0x7FFFFFFFFFFFFFFFULL;
        }
        Ref_1407D21C0* pTo = pData;
        for (; pFrom != pEnd; ++pTo, ++pFrom)
            pTo->Take(*pFrom);
        nSize = nCount;
    }

    __forceinline void Steal(Array_1407D21C0& t)
    {
            nCapacity &= 0x7FFFFFFFFFFFFFFFULL;
            pData = t.pData;
            nSize = t.nSize;
            nCapacity = t.nCapacity & 0x7FFFFFFFFFFFFFFFULL;
            t.nCapacity &= 0x8000000000000000ULL;
            t.pData = nullptr;
            t.nSize = 0;
    }
    __forceinline void GiveTo(Array_1407D21C0& o)
    {
        Ref_1407D21C0* const pNew = pData;
        o.nCapacity &= 0x7FFFFFFFFFFFFFFFULL;
        o.pData = pNew;
        o.nSize = nSize;
        o.nCapacity = nCapacity & 0x7FFFFFFFFFFFFFFFULL;
        nCapacity &= 0x8000000000000000ULL;
        pData = nullptr;
        nSize = 0;
    }
    __forceinline void MoveInto(Array_1407D21C0& o)
    {
        if (IsOwned())
            GiveTo(o);
        else
        {
            o.nSize = 0;
            o.Append(pData, pData + nSize);
        }
    }
    Array_1407D21C0& operator=(Array_1407D21C0&& t);   // 0x00000001407D21C0
};

__forceinline void MoveTo(Array_1407D21C0* pTo, Array_1407D21C0* pFrom)
{
    for (Ref_1407D21C0 *p = pTo->pData, *pEnd = pTo->pData + pTo->nSize; p != pEnd; ++p)
        p->~Ref_1407D21C0();
    pTo->Free();
    pFrom->MoveInto(*pTo);
}
// Takes the other array's contents: its storage where it owns that, its elements one by one otherwise.
// 0x00000001407D21C0
Array_1407D21C0& Array_1407D21C0::operator=(Array_1407D21C0&& t)
{
    Array_1407D21C0* pTo = this; Array_1407D21C0* pFrom = &t;
    if (pTo != pFrom)
        MoveTo(pTo, pFrom);
    return *this;
}
