// Layout from the verified 0x14068A980 unit.
struct Pair_14068A790
{
    long long a;
    long long b;
};

struct Block_14068A790
{
    long long n00;                          // 0x00
    Pair_14068A790 t08;                     // 0x08
    char pad18[0x88];
};

#pragma pack(push, 4)
struct Target_14068A790
{
    char pad00[0xB4];
    Block_14068A790 tBlock;                 // 0xB4
};
#pragma pack(pop)

struct Object_14068A790
{
    char pad000[0x7D8];
    unsigned char aFlags[0x10];             // 0x7D8
    int nFlags;                             // 0x7E8
    int nCurrent;                           // 0x7EC
    char pad7F0[0x08];
    Target_14068A790* pTarget;              // 0x7F8
    Block_14068A790 tBlock;                 // 0x800
    char pad8A0[0x928 - 0x8A0];
    Pair_14068A790 t928;                    // 0x928
};

// From the verified 0x14068AA30 unit.
struct View_14068AA30 {const char* text;unsigned long long size;};
struct Widget_14068AA30;
long long sub_000000014068AA30(Widget_14068AA30* p, const View_14068AA30* q);   // 0x000000014068AA30

void sub_000000014068A3E0(Object_14068A790* pThis, int nIndex);   // 0x000000014068A3E0

// Clears the named entry's flag (moving off it when it is the current one); when at most one flag is left set,
// publishes the block (with 0x928 copied into it) to the target.
// 0x000000014068A790
void sub_000000014068A790(Object_14068A790* pThis, const View_14068AA30* pName)
{
    View_14068AA30 tName = { pName->text, pName->size };
    const int nIndex = (int)sub_000000014068AA30(reinterpret_cast<Widget_14068AA30*>(pThis), &tName);
    pThis->aFlags[nIndex] = 0;
    if (pThis->nCurrent == nIndex)
        sub_000000014068A3E0(pThis, 0);
    long long nSet = 0;   // std::count's difference type
    for (const unsigned char* p = pThis->aFlags, *pEnd = pThis->aFlags + pThis->nFlags; p != pEnd; ++p)
        if (*p == 1)
            ++nSet;
    if ((int)nSet <= 1)
    {
        pThis->tBlock.t08 = pThis->t928;
        pThis->pTarget->tBlock = pThis->tBlock;
    }
}
