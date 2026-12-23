typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Field_14053A230
{
    void* aData[3];

    Field_14053A230(const Field_14053A230& other);   // 0x000000014053A230
};

struct Field_14053A110
{
    void* aData[3];

    Field_14053A110(const Field_14053A110& other);   // 0x000000014053A110
};

struct First_140538340
{
    Field_14053A230 value;                  // 0x00
    bool bSet;                              // 0x18
};

struct Second_140538340
{
    Field_14053A110 value;                  // 0x00
    bool bSet;                              // 0x18
};

struct Value_140538340
{
    First_140538340 first;                  // 0x00
    Second_140538340 second;                // 0x20
};

struct Entry_140538340
{
    unsigned long long nKey;                // 0x00
    Value_140538340 value;                  // 0x08
};

// Copy-constructs [pFirst, pLast) into the uninitialised memory at pDest and returns the end of the copies.
// 0x0000000140538340
Entry_140538340* sub_0000000140538340(Entry_140538340* pFirst, Entry_140538340* pLast, Entry_140538340* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (pDest) Entry_140538340(*pFirst);
    }
    return pDest;
}
