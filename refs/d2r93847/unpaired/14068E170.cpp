// Destroys the 0x100-byte elements of [pFirst, pLast) with 0x14080B7E0. Written from the disassembly.

struct sub_000000014068E170_Element
{
    unsigned char aData[0x100];
};

struct sub_000000014080B7E0_Self;
void sub_000000014080B7E0(sub_000000014080B7E0_Self* pSelf);   // 0x000000014080B7E0

// 0x000000014068E170
void sub_000000014068E170(sub_000000014068E170_Element* pFirst, sub_000000014068E170_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014080B7E0(reinterpret_cast<sub_000000014080B7E0_Self*>(pFirst));
}
