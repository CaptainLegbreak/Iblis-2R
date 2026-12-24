#include <string.h>
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_140909440;
struct AllocatorTable_140909440
{
    void* p00;
    void* (*Allocate)(Allocator_140909440*, unsigned long long nSize, unsigned long long nAlign);
    void* p10;
    void* p18;
    void (*Free)(Allocator_140909440*, void* pMemory);
};
struct Allocator_140909440
{
    AllocatorTable_140909440* pVtbl;        // 0x00
};
inline Allocator_140909440* GetAllocator() { return reinterpret_cast<Allocator_140909440*>(sub_0000000140B3AC60()); }

struct Element_140909440
{
    float aValues[8];
};

struct Array_140909440
{
    Element_140909440* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Element_140909440* begin() const { return pData; }
    __forceinline Element_140909440* end() const { return pData + nCount; }
    static __forceinline Element_140909440* CopyRange(const Element_140909440* pFrom, const Element_140909440* pEnd, Element_140909440* pTo)
    {
        const size_t n = pEnd - pFrom;
        memcpy(pTo, pFrom, n * sizeof(Element_140909440));
        return pTo + n;
    }
    static __forceinline void Construct(const Element_140909440* pFrom, const Element_140909440* pEnd, Element_140909440* pTo)
    {
        for (; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Element_140909440(*pFrom);
    }

    // Copies the other array's elements, in place where they fit.
    // 0x0000000140909440
    __declspec(noinline) Array_140909440& Assign_140909440(const Array_140909440& rOther)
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
                Element_140909440* const pTo = CopyRange(rOther.pData, rOther.pData + nCount, pData);
                Construct(rOther.pData + nCount, rOther.end(), pTo);
                nCount = rOther.nCount;
            }
            else
            {
                if (!bNotOwned)
                {
                    Element_140909440* const pOld = pData;
                    Allocator_140909440* const pAllocator = GetAllocator();
                    pAllocator->pVtbl->Free(pAllocator, pOld);
                    pData = nullptr;
                    nNewCount = rOther.nCount;
                }
                Allocator_140909440* const pAllocator = GetAllocator();
                auto pfnAllocate = pAllocator->pVtbl->Allocate;
                Element_140909440* const pNew = static_cast<Element_140909440*>(pfnAllocate(pAllocator, nNewCount * sizeof(Element_140909440), 16));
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
void Keep_140909440(Array_140909440* pTo, const Array_140909440* pFrom) { pTo->Assign_140909440(*pFrom); }
