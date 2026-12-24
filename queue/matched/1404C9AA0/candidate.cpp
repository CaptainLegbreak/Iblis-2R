typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Field_1404CB990
{
    void* aData[3];

    Field_1404CB990(const Field_1404CB990& other);   // 0x00000001404CB990
};

struct Field_1404CB870
{
    void* aData[3];

    Field_1404CB870(const Field_1404CB870& other);   // 0x00000001404CB870
};

struct First_1404C9AA0
{
    Field_1404CB990 value;                  // 0x00
    bool bSet;                              // 0x18
};

struct Second_1404C9AA0
{
    Field_1404CB870 value;                  // 0x00
    bool bSet;                              // 0x18
};

struct Value_1404C9AA0
{
    First_1404C9AA0 first;                  // 0x00
    Second_1404C9AA0 second;                // 0x20
};

struct Item_1404CF220
{
    unsigned long long nKey;                // 0x00
    Value_1404C9AA0 value;                  // 0x08
};

// Copy-constructs [pFirst, pLast) into the uninitialised memory at pDest and returns the end of the copies.
// 0x00000001404C9AA0
Item_1404CF220* sub_00000001404C9AA0(Item_1404CF220* pFirst, Item_1404CF220* pLast, Item_1404CF220* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        new (pDest) Item_1404CF220(*pFirst);
    }
    return pDest;
}
