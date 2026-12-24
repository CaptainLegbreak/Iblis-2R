typedef void (*FreeFunc)(void* p);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Buffers_140B090F0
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

// Frees the eight buffers the block owns, then the block itself, through the free hook at 0x1418A86E8.
// 0x0000000140B090F0
void sub_0000000140B090F0(Buffers_140B090F0* pBlock)
{
    gpfn_00000001418A86E8(pBlock->p38);
    gpfn_00000001418A86E8(pBlock->p28);
    gpfn_00000001418A86E8(pBlock->p18);
    gpfn_00000001418A86E8(pBlock->p20);
    gpfn_00000001418A86E8(pBlock->p08);
    gpfn_00000001418A86E8(pBlock->p10);
    gpfn_00000001418A86E8(pBlock->p48);
    gpfn_00000001418A86E8(pBlock->p40);
    gpfn_00000001418A86E8(pBlock);
}
