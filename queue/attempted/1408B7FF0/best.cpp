// 0x00000001408B7FF0  lane 2r-djd1
// Move-constructs the range [pFirst, pLast) of 0x30-byte pairs into raw storage at pDest (each half is a 0x18-byte
// object with an out-of-line move constructor).
struct Value_1408B7FF0
{
    Value_1408B7FF0(Value_1408B7FF0&& tOther);   // 0x00000001408C6770
    void* p00;
    void* p08;
    void* p10;
};

struct Pair_1408B7FF0
{
    Value_1408B7FF0 tFirst;                     // 0x00
    Value_1408B7FF0 tSecond;                    // 0x18
};

inline void* operator new(unsigned long long, void* pWhere) { __assume(pWhere != 0); return pWhere; }

// Constructs in place through a reference, so the storage is known to exist.
inline void ConstructInPlace(Pair_1408B7FF0& tDest, Pair_1408B7FF0&& tSource)
{
    new (&tDest) Pair_1408B7FF0(static_cast<Pair_1408B7FF0&&>(tSource));
}

// 0x00000001408B7FF0
void sub_00000001408B7FF0(void* pAllocator, Pair_1408B7FF0* pFirst, Pair_1408B7FF0* pLast, Pair_1408B7FF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ConstructInPlace(*pDest, static_cast<Pair_1408B7FF0&&>(*pFirst));
}
