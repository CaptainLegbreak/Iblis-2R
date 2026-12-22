#include <new>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void* sub_00000001408DC8A0(void* pUnused, unsigned long long nMinimum);   // 0x00000001408DC8A0

struct Element_1408DC7E0
{
    unsigned long long n00;
    unsigned long long n08;
    Element_1408DC7E0(const Element_1408DC7E0& t) : n00(LoadB(t.n00)), n08(t.n08) {}
};

struct Capacity_1408DC8A0
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};
extern void* g_0000000141E4EB40;              // 0x0000000141E4EB40
extern unsigned long long g_0000000141E4EB48; // 0x0000000141E4EB48
extern long long g_0000000141E4EB50;          // 0x0000000141E4EB50

inline Element_1408DC7E0* CopyRange_1408DC7E0(const Element_1408DC7E0* pFirst, const Element_1408DC7E0* pLast, Element_1408DC7E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (pDest) Element_1408DC7E0(*pFirst);
    }
    return pDest;
}

// Reserve of a global vector of 16-byte elements: moves them into a bigger block when nRequired does not fit.
// 0x00000001408DC7E0
void sub_00000001408DC7E0(void* pUnused, unsigned long long nRequired)
{
    Capacity_1408DC8A0* pCap = (Capacity_1408DC8A0*)&g_0000000141E4EB50;
    if (nRequired > pCap->nCapacity)
    {
        Element_1408DC7E0* pNew = (Element_1408DC7E0*)sub_00000001408DC8A0(pUnused, nRequired);
        CopyRange_1408DC7E0((Element_1408DC7E0*)g_0000000141E4EB40, (Element_1408DC7E0*)g_0000000141E4EB40 + g_0000000141E4EB48, pNew);
        if (!pCap->bFlag)
        {
            void* pOld = g_0000000141E4EB40;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        g_0000000141E4EB40 = pNew;
        pCap->bFlag = 0;
    }
}
