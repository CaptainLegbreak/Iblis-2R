struct Element_140538710 { char aData[0xC8]; };

struct Object_140538710
{
    char pad00[0x38];
    Element_140538710* pFirst;              // 0x38
    Element_140538710* pLast;               // 0x40
};

void sub_0000000140539A60(Element_140538710* pElement); // 0x0000000140539A60

// 0x0000000140538710
void sub_0000000140538710(Object_140538710* pThis)
{
    Element_140538710* pLast = pThis->pLast;
    Element_140538710* pFirst = pThis->pFirst;
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140539A60(pFirst);
    pThis->pLast = pThis->pFirst;
}
