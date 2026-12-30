#include <string.h>

void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// The program's own allocation for its standard containers.
template<class T> struct Allocator_1412D2950
{
    T* allocate(unsigned long long n) { return static_cast<T*>(sub_0000000140752F30(n * sizeof(T))); }
    void deallocate(T* p, unsigned long long n) { sub_0000000140752EC0(p, n * sizeof(T)); }
};
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only throws, so it never returns; the original ends the call with int3

// std::vector<unsigned char>, written out.
struct VectorData_1412D2950
{
    unsigned char* pFirst;                // 0x00
    unsigned char* pLast;                 // 0x08
    unsigned char* pEnd;                  // 0x10
};
struct VectorPair_1412D2950 : Allocator_1412D2950<unsigned char>
{
    VectorData_1412D2950 tValue;                     // 0x00
};
struct ByteVector_1412D2830
{
    VectorPair_1412D2950 tPair;

    Allocator_1412D2950<unsigned char>& GetAllocator() { return tPair; }
    typedef unsigned char* pointer;
    typedef unsigned long long size_type;
    size_type Capacity() const { auto& t = tPair.tValue; return static_cast<size_type>(t.pEnd - t.pFirst); }
    __forceinline size_type CalculateGrowth(const size_type nNewSize) const
    {
        const size_type nOldCapacity = Capacity();
        const size_type nMax = 0x7FFFFFFFFFFFFFFFull;
        if (nOldCapacity > nMax - nOldCapacity / 2)
            return nMax;
        const size_type nGeometric = nOldCapacity + nOldCapacity / 2;
        if (nGeometric < nNewSize)
            return nNewSize;
        return nGeometric;
    }
    __forceinline void ChangeArray(const pointer pNew, const size_type nNewSize, const size_type nNewCapacity)
    {
        auto& tData = tPair.tValue;
        pointer& pFirst = tData.pFirst;
        pointer& pLast = tData.pLast;
        pointer& pEnd = tData.pEnd;
        if (pFirst)
        {
            GetAllocator().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
        }
        pFirst = pNew;
        pLast = pNew + nNewSize;
        pEnd = pNew + nNewCapacity;
    }
    static __forceinline pointer Move(const pointer pFrom, const pointer pTo, const pointer pDest)
    {
        memcpy(pDest, pFrom, pTo - pFrom);
        return pDest + (pTo - pFrom);
    }
    __forceinline pointer EmplaceReallocate(const pointer pWhere, const unsigned char& nByte)
    {
        auto& tAllocator = GetAllocator();
        auto& tData = tPair.tValue;
        pointer& pFirst = tData.pFirst;
        pointer& pLast = tData.pLast;
        const auto nWhere = static_cast<size_type>(pWhere - pFirst);
        const auto nOldSize = static_cast<size_type>(pLast - pFirst);
        if (nOldSize == 0x7FFFFFFFFFFFFFFFull)
            sub_0000000140177220();
        const size_type nNewSize = nOldSize + 1;
        const size_type nNewCapacity = CalculateGrowth(nNewSize);
        const pointer pNew = tAllocator.allocate(nNewCapacity);
        *(pNew + nWhere) = nByte;
        if (pWhere == pLast)
        {
            Move(pFirst, pLast, pNew);
        }
        else
        {
            Move(pFirst, pWhere, pNew);
            Move(pWhere, pLast, pNew + nWhere + 1);
        }
        ChangeArray(pNew, nNewSize, nNewCapacity);
        return pNew + nWhere;
    }
};

// push_back of std::vector<unsigned char>: puts a byte behind the last one, in a larger block when there is no room.
// 0x00000001412D2950
void sub_00000001412D2950(ByteVector_1412D2830* pThis, const unsigned char& nValue)
{
    auto& tData = pThis->tPair.tValue;
    unsigned char* const pLast = tData.pLast;
    if (pLast != tData.pEnd)
    {
        *pLast = nValue;
        ++tData.pLast;
        return;
    }
    pThis->EmplaceReallocate(tData.pLast, nValue);
}
