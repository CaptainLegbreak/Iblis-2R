typedef void (*Free_140B83060)(void* p);
extern Free_140B83060 gpfn_0000000141997548;   // 0x0000000141997548

struct Buffers_140B83060
{
    void* p00;      // 0x00
    void* p08;      // 0x08
    void* p10;      // 0x10
    void* p18;      // 0x18
    void* p20;      // 0x20
    void* p28;      // 0x28
    void* p30;      // 0x30
    void* p38;      // 0x38
    void* p40;      // 0x40
    void* p48;      // 0x48
};

// Frees the eight buffers the block owns, then the block itself, through the free hook at 0x141997548.
// 0x0000000140B83060
void sub_0000000140B83060(Buffers_140B83060* pBlock)
{
    gpfn_0000000141997548(pBlock->p38);
    gpfn_0000000141997548(pBlock->p28);
    gpfn_0000000141997548(pBlock->p18);
    gpfn_0000000141997548(pBlock->p20);
    gpfn_0000000141997548(pBlock->p08);
    gpfn_0000000141997548(pBlock->p10);
    gpfn_0000000141997548(pBlock->p48);
    gpfn_0000000141997548(pBlock->p40);
    gpfn_0000000141997548(pBlock);
}
