// Destroys the 0x1A0-byte elements of [pFirst, pLast) with 0x140FC21F0. Written from the disassembly.

struct sub_0000000140DAFB50_Element
{
    unsigned char aData[0x1A0];
};

void sub_0000000140FC21F0(sub_0000000140DAFB50_Element* pElement);   // 0x0000000140FC21F0

// 0x0000000140DAFB50
void sub_0000000140DAFB50(sub_0000000140DAFB50_Element* pFirst, sub_0000000140DAFB50_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140FC21F0(pFirst);
}
