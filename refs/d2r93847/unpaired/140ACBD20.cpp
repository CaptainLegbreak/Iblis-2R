// Random integer in [nMin, nMax] from the generator at +0x08 (0x140C06410). Written from the disassembly.

struct sub_0000000140ACBD20_Self
{
    char _unk0x00[0x8];
    unsigned char aGenerator[0x8];                   // +0x08
};

unsigned int sub_0000000140C06410(void* pGenerator);   // 0x0000000140C06410

// 0x0000000140ACBD20
unsigned int sub_0000000140ACBD20(sub_0000000140ACBD20_Self* pSelf, unsigned int nMin, unsigned int nMax)
{
    return nMin + sub_0000000140C06410(pSelf->aGenerator) % (nMax - nMin + 1);
}
