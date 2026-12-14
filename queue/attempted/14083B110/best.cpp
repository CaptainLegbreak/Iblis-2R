typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

// 0x18-byte element: the two pointers move (the source is cleared), the rest copies.
struct Entry_14083B110
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    int n10;                            // 0x10
    bool b14;                           // 0x14
    bool b15;                           // 0x15

    Entry_14083B110(Entry_14083B110&& other)
    {
        p00 = other.p00;
        p08 = other.p08;
        other.p00 = 0;
        other.p08 = 0;
        n10 = other.n10;
        b14 = other.b14;
        b15 = other.b15;
    }
};

void sub_00000001405B7050(void* pFirst, void* pLast);   // 0x00000001405B7050

// Moves [pFirst, pLast) into raw storage at pDest and returns the end of the moved range.
// 0x000000014083B110
Entry_14083B110* sub_000000014083B110(void* pAllocator, Entry_14083B110* pFirst, Entry_14083B110* pLast, Entry_14083B110* pDest)
{
    Entry_14083B110* pOut = pDest;
    for (; pFirst != pLast; ++pFirst)
        new (pOut++) Entry_14083B110(static_cast<Entry_14083B110&&>(*pFirst));
    sub_00000001405B7050(pOut, pOut);
    return pOut;
}
