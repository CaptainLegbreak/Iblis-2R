struct Element_1404C9E70 { char aData[0xC8]; };

struct Object_1404C9E70
{
    char pad00[0x38];
    Element_1404C9E70* pFirst;              // 0x38
    Element_1404C9E70* pLast;               // 0x40
};

void sub_00000001404CB1C0(Element_1404C9E70* pElement); // 0x00000001404CB1C0

// 0x00000001404C9E70
void sub_00000001404C9E70(Object_1404C9E70* pThis)
{
    Element_1404C9E70* pLast = pThis->pLast;
    Element_1404C9E70* pFirst = pThis->pFirst;
    for (; pFirst != pLast; ++pFirst)
        sub_00000001404CB1C0(pFirst);
    pThis->pLast = pThis->pFirst;
}
