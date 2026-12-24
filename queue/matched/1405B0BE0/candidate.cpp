// Swaps two values: an aligned 80-byte block, the part swapped by 0x1405C95A0, 16 bytes and two flags.
#include <xmmintrin.h>

struct Block_1405B0BE0
{
    __m128 a[5];                            // 0x00
};
struct Part_1405B0BE0
{
    unsigned char aData[0x120];
};
void sub_00000001405C95A0(Part_1405B0BE0* pLeft, Part_1405B0BE0* pRight);   // 0x00000001405C95A0

struct Value_1405B0BE0
{
    Block_1405B0BE0 tBlock;                 // 0x000
    Part_1405B0BE0 tPart;                   // 0x050
    unsigned char aBytes[16];               // 0x170
    bool b180;                              // 0x180
    bool b181;                              // 0x181
};

template <class T> __forceinline void Swap_1405B0BE0(T& l, T& r)
{
    T t = l;
    l = r;
    r = t;
}

// 0x00000001405B0BE0
void sub_00000001405B0BE0(Value_1405B0BE0* pLeft, Value_1405B0BE0* pRight)
{
    Swap_1405B0BE0(pLeft->tBlock, pRight->tBlock);
    sub_00000001405C95A0(&pLeft->tPart, &pRight->tPart);
    for (int i = 0; i < 16; ++i)
        Swap_1405B0BE0(pLeft->aBytes[i], pRight->aBytes[i]);
    Swap_1405B0BE0(pLeft->b180, pRight->b180);
    Swap_1405B0BE0(pLeft->b181, pRight->b181);
}
