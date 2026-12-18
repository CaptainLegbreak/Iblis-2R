// Destroys the 0x68-byte elements of [pFirst, pLast) with 0x1401D5360. Written from the disassembly.

struct sub_00000001401CD0A0_Element
{
    unsigned char aData[0x68];
};

void sub_00000001401D5360(sub_00000001401CD0A0_Element* pElement);   // 0x00000001401D5360

// 0x00000001401CD0A0
void sub_00000001401CD0A0(sub_00000001401CD0A0_Element* pFirst, sub_00000001401CD0A0_Element* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001401D5360(pFirst);
}
