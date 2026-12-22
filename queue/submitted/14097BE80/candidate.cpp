#include <string.h>
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_14097BE80;
struct AllocatorTable_14097BE80
{
    void* p00;
    void* (*Allocate)(Allocator_14097BE80*, unsigned long long nSize, unsigned long long nAlign);
    void* p10;
    void* p18;
    void (*Free)(Allocator_14097BE80*, void* pMemory);
};
struct Allocator_14097BE80
{
    AllocatorTable_14097BE80* pVtbl;        // 0x00
};
inline Allocator_14097BE80* GetAllocator() { return reinterpret_cast<Allocator_14097BE80*>(sub_0000000140BB4BD0()); }

struct Element_14097BE80
{
    float aValues[8];
};

struct Array_14097BE80
{
    Element_14097BE80* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Element_14097BE80* begin() const { return pData; }
    __forceinline Element_14097BE80* end() const { return pData + nCount; }
    static __forceinline Element_14097BE80* CopyRange(const Element_14097BE80* pFrom, const Element_14097BE80* pEnd, Element_14097BE80* pTo)
    {
        const size_t n = pEnd - pFrom;
        memcpy(pTo, pFrom, n * sizeof(Element_14097BE80));
        return pTo + n;
    }
    static __forceinline void Construct(const Element_14097BE80* pFrom, const Element_14097BE80* pEnd, Element_14097BE80* pTo)
    {
        for (; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Element_14097BE80(*pFrom);
    }

    // Copies the other array's elements, in place where they fit.
    // 0x000000014097BE80
    __declspec(noinline) Array_14097BE80& Assign_14097BE80(const Array_14097BE80& rOther)
    {
        if (this != &rOther)
        {
            unsigned long long nNewCount = rOther.nCount;
            if (nNewCount <= nCount)
            {
                CopyRange(rOther.pData, rOther.pData + nNewCount, pData);
                nCount = rOther.nCount;
            }
            else if (nNewCount <= nCapacity)
            {
                Element_14097BE80* const pTo = CopyRange(rOther.pData, rOther.pData + nCount, pData);
                Construct(rOther.pData + nCount, rOther.end(), pTo);
                nCount = rOther.nCount;
            }
            else
            {
                if (!bNotOwned)
                {
                    Element_14097BE80* const pOld = pData;
                    Allocator_14097BE80* const pAllocator = GetAllocator();
                    pAllocator->pVtbl->Free(pAllocator, pOld);
                    pData = nullptr;
                    nNewCount = rOther.nCount;
                }
                Allocator_14097BE80* const pAllocator = GetAllocator();
                auto pfnAllocate = pAllocator->pVtbl->Allocate;
                Element_14097BE80* const pNew = static_cast<Element_14097BE80*>(pfnAllocate(pAllocator, nNewCount * sizeof(Element_14097BE80), 16));
                Construct(rOther.begin(), rOther.end(), pNew);
                nCount = rOther.nCount;
                nCapacity = rOther.nCount;
                pData = pNew;
                bNotOwned = 0;
            }
        }
        return *this;
    }
};
void Keep_14097BE80(Array_14097BE80* pTo, const Array_14097BE80* pFrom) { pTo->Assign_14097BE80(*pFrom); }
