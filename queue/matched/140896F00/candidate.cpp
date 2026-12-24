#include <string.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, int nAlign);   // slot 1
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // slot 4
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

inline void* Allocate(unsigned long long nSize)
{
    return !nSize ? nullptr : reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Allocate(nSize, 4);
}
inline void Free(void* pMemory)
{
    if (pMemory)
        reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(pMemory);
}

struct Element_140896F00
{
    float aValues[4];
};

struct Array_140896F00
{
    Element_140896F00* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Element_140896F00* CopyRange(const Element_140896F00* pFrom, const Element_140896F00* pEnd, Element_140896F00* pTo)
    {
        const size_t n = pEnd - pFrom;
        memcpy(pTo, pFrom, n * sizeof(Element_140896F00));
        return pTo + n;
    }
    static __forceinline void Construct(const Element_140896F00* pFrom, const Element_140896F00* pEnd, Element_140896F00* pTo)
    {
        for (; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Element_140896F00(*pFrom);
    }

    // Copies the other array's elements, in place where they fit.
    // 0x0000000140896F00
    __declspec(noinline) Array_140896F00& Assign_140896F00(const Array_140896F00& rOther)
    {
        if (this != &rOther)
        {
            if (rOther.nCount <= nCount)
            {
                CopyRange(rOther.pData, rOther.pData + rOther.nCount, pData);
                nCount = rOther.nCount;
            }
            else if (rOther.nCount <= nCapacity)
            {
                Element_140896F00* const pTo = CopyRange(rOther.pData, rOther.pData + nCount, pData);
                Construct(rOther.pData + nCount, rOther.pData + rOther.nCount, pTo);
                nCount = rOther.nCount;
            }
            else
            {
                if (!bNotOwned)
                {
                    Free(pData);
                    pData = nullptr;
                }
                Element_140896F00* const pNew = static_cast<Element_140896F00*>(Allocate(rOther.nCount * sizeof(Element_140896F00)));
                Construct(rOther.pData, rOther.pData + rOther.nCount, pNew);
                nCount = rOther.nCount;
                nCapacity = rOther.nCount;
                pData = pNew;
                bNotOwned = 0;
            }
        }
        return *this;
    }
};
void Keep_140896F00(Array_140896F00* pTo, const Array_140896F00* pFrom) { pTo->Assign_140896F00(*pFrom); }
