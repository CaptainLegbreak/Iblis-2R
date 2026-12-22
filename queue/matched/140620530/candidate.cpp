// Swaps two values: an aligned 80-byte block, the part swapped by 0x140638F10, 16 bytes and two flags.
#include <xmmintrin.h>

struct Block_140620530
{
    __m128 a[5];                            // 0x00
};
struct Part_140620530
{
    unsigned char aData[0x120];
};
void sub_0000000140638F10(Part_140620530* pLeft, Part_140620530* pRight);   // 0x0000000140638F10

struct Value_140620530
{
    Block_140620530 tBlock;                 // 0x000
    Part_140620530 tPart;                   // 0x050
    unsigned char aBytes[16];               // 0x170
    bool b180;                              // 0x180
    bool b181;                              // 0x181
};

template <class T> __forceinline void Swap_140620530(T& l, T& r)
{
    T t = l;
    l = r;
    r = t;
}

// 0x0000000140620530
void sub_0000000140620530(Value_140620530* pLeft, Value_140620530* pRight)
{
    Swap_140620530(pLeft->tBlock, pRight->tBlock);
    sub_0000000140638F10(&pLeft->tPart, &pRight->tPart);
    for (int i = 0; i < 16; ++i)
        Swap_140620530(pLeft->aBytes[i], pRight->aBytes[i]);
    Swap_140620530(pLeft->b180, pRight->b180);
    Swap_140620530(pLeft->b181, pRight->b181);
}
