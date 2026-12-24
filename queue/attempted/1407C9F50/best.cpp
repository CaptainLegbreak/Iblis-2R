typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

// 0x18-byte element: the two pointers move (the source is cleared), the rest copies.
struct Entry_1407C9F50
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    int n10;                            // 0x10
    bool b14;                           // 0x14
    bool b15;                           // 0x15

    Entry_1407C9F50(Entry_1407C9F50&& other)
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

void sub_0000000140548580(void* pFirst, void* pLast);   // 0x0000000140548580

// Moves [pFirst, pLast) into raw storage at pDest and returns the end of the moved range.
// 0x00000001407C9F50
Entry_1407C9F50* sub_00000001407C9F50(void* pAllocator, Entry_1407C9F50* pFirst, Entry_1407C9F50* pLast, Entry_1407C9F50* pDest)
{
    Entry_1407C9F50* pOut = pDest;
    for (; pFirst != pLast; ++pFirst)
        new (pOut++) Entry_1407C9F50(static_cast<Entry_1407C9F50&&>(*pFirst));
    sub_0000000140548580(pOut, pOut);
    return pOut;
}
