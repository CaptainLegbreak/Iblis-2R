// Destroys the 0x190-byte elements of [pFirst, pLast) with 0x14069B330. Written from the disassembly.

struct sub_000000014068B2F0_Element
{
    unsigned char aData[0x190];
};

void sub_000000014069B330(sub_000000014068B2F0_Element* pElement);   // 0x000000014069B330

// 0x000000014068B2F0
void sub_000000014068B2F0(sub_000000014068B2F0_Element* pFirst, sub_000000014068B2F0_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014069B330(pFirst);
}
