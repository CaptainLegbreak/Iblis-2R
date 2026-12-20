typedef unsigned long long size_t;
#define __PLACEMENT_NEW_INLINE
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Part1_140839CB0
{
    unsigned char aData[0xB8];

    Part1_140839CB0(const Part1_140839CB0& tOther);   // 0x00000001402A5050
};

struct Part2_140839CB0
{
    unsigned char aData[0x58];

    Part2_140839CB0(const Part2_140839CB0& tOther);   // 0x000000014051EDB0
};

struct Element_140705F70
{
    Part1_140839CB0 tFirst;                 // 0x00
    Part2_140839CB0 tSecond;                // 0xB8
    double dValue;                          // 0x110
    int nA;                                 // 0x118
    int nB;                                 // 0x11C
    bool bFlag;                             // 0x120
};

void sub_0000000140705F70(Element_140705F70* pFirst, Element_140705F70* pLast);   // 0x0000000140705F70

// Destroys what was built so far unless released.
struct Backout_140839CB0
{
    Element_140705F70* pFirst;
    Element_140705F70* pLast;

    ~Backout_140839CB0() { sub_0000000140705F70(pFirst, pLast); }
    Element_140705F70* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Copies [pFirst, pLast) into the uninitialised storage at pDest and returns the end of the copies.
// 0x0000000140839CB0
Element_140705F70* sub_0000000140839CB0(void* pAllocator, const Element_140705F70* pFirst, const Element_140705F70* pLast, Element_140705F70* pDest)
{
    Backout_140839CB0 tBackout = { pDest, pDest };
    for (; pFirst != pLast; ++pFirst)
    {
        ::new (static_cast<void*>(tBackout.pLast)) Element_140705F70(*pFirst);
        ++tBackout.pLast;
    }
    return tBackout.Release();
}
