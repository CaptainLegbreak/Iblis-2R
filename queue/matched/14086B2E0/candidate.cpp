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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void* sub_000000014086B3A0(void* pUnused, unsigned long long nMinimum);   // 0x000000014086B3A0

struct Element_14086B2E0
{
    unsigned long long n00;
    unsigned long long n08;
    Element_14086B2E0(const Element_14086B2E0& t) : n00(LoadB(t.n00)), n08(t.n08) {}
};

struct Capacity_14086B3A0
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};
extern void* g_0000000141D5F890;              // 0x0000000141D5F890
extern unsigned long long g_0000000141D5F898; // 0x0000000141D5F898
extern long long g_0000000141D5F8A0;          // 0x0000000141D5F8A0

inline Element_14086B2E0* CopyRange_14086B2E0(const Element_14086B2E0* pFirst, const Element_14086B2E0* pLast, Element_14086B2E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (pDest) Element_14086B2E0(*pFirst);
    }
    return pDest;
}

// Reserve of a global vector of 16-byte elements: moves them into a bigger block when nRequired does not fit.
// 0x000000014086B2E0
void sub_000000014086B2E0(void* pUnused, unsigned long long nRequired)
{
    Capacity_14086B3A0* pCap = (Capacity_14086B3A0*)&g_0000000141D5F8A0;
    if (nRequired > pCap->nCapacity)
    {
        Element_14086B2E0* pNew = (Element_14086B2E0*)sub_000000014086B3A0(pUnused, nRequired);
        CopyRange_14086B2E0((Element_14086B2E0*)g_0000000141D5F890, (Element_14086B2E0*)g_0000000141D5F890 + g_0000000141D5F898, pNew);
        if (!pCap->bFlag)
        {
            void* pOld = g_0000000141D5F890;
            sub_0000000140B3AC60()->Free(pOld);
        }
        g_0000000141D5F890 = pNew;
        pCap->bFlag = 0;
    }
}
