struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// non-original: the allocation goes through a function pointer kept in a local.
typedef void* (__thiscall *AllocateFunction_1408FAA80)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
__forceinline void* Allocate_1408FAA80(unsigned long long nSize, unsigned long long nAlign)
{
    IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
    const AllocateFunction_1408FAA80 pfnAllocate = (*(AllocateFunction_1408FAA80**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, nAlign);
}

struct Count_1408FAA80
{
    unsigned long long n;
};

// An array of ints. The top bit of the capacity says the storage belongs to someone else.
struct Array_1408FAA80
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline bool IsOwned() const { return nCapacity >= 0; }
    __forceinline unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFULL; }
    __forceinline void Free()
    {
        if (IsOwned())
        {
            int* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
    __forceinline void Append(const int* pFrom, const int* pEnd)
    {
        // non-original: the count is a struct's one member, which decides who gets which register.
        Count_1408FAA80 tCount;
        tCount.n = pEnd - pFrom;
        unsigned long long& nCount = tCount.n;
        if (nCount > Capacity() || IsOwned())
        {
            pData = (int*)Allocate_1408FAA80(nCount * sizeof(int), 4);
            nCapacity = nCount & 0x7FFFFFFFFFFFFFFFULL;
        }
        int* pTo = pData;
        while (pFrom != pEnd) { const int n = *pFrom; ++pFrom; *pTo = n; ++pTo; }
        nSize = nCount;
    }
    __forceinline void GiveTo(Array_1408FAA80& o)
    {
        int* const pNew = pData;
        o.nCapacity &= 0x7FFFFFFFFFFFFFFFULL;
        o.pData = pNew;
        o.nSize = nSize;
        o.nCapacity = nCapacity & 0x7FFFFFFFFFFFFFFFULL;
        nCapacity &= 0x8000000000000000ULL;
        pData = nullptr;
        nSize = 0;
    }
    __forceinline void MoveInto(Array_1408FAA80& o)
    {
        if (IsOwned())
            GiveTo(o);
        else
        {
            o.nSize = 0;
            o.Append(pData, pData + nSize);
        }
    }
    Array_1408FAA80& operator=(Array_1408FAA80&& t);   // 0x00000001408FAA80
};

__forceinline void MoveTo(Array_1408FAA80* pTo, Array_1408FAA80* pFrom)
{
    pTo->Free();
    pFrom->MoveInto(*pTo);
}

// Takes the other array's contents: its storage where it owns that, its elements one by one otherwise.
// 0x00000001408FAA80
Array_1408FAA80& Array_1408FAA80::operator=(Array_1408FAA80&& t)
{
    Array_1408FAA80* pTo = this;
    Array_1408FAA80* pFrom = &t;
    if (pTo != pFrom)
        MoveTo(pTo, pFrom);
    return *this;
}
