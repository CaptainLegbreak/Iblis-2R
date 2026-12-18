// 0x0000000141BC5C00  constructor (D2R-only, library code)
// Clears the first three pointers, sets +0x18 to -1 and +0x20 to 1, and finishes through 0x141BC6680; returns the
// object.

struct Unk_141BC5C00
{
    void* p00;                                         // +0x00
    void* p08;                                         // +0x08
    void* p10;                                         // +0x10
    long long n18;                                     // +0x18
    int n20;                                           // +0x20
};

void sub_0000000141BC6680(Unk_141BC5C00* pThis);   // 0x0000000141BC6680

// 0x0000000141BC5C00
Unk_141BC5C00* sub_0000000141BC5C00(Unk_141BC5C00* pThis)
{
    pThis->n18 = -1;
    pThis->p00 = nullptr;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pThis->n20 = 1;
    sub_0000000141BC6680(pThis);
    return pThis;
}
