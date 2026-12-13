struct Element_140574BC0 { char aData[0xD8]; };

struct Object_140574BC0
{
    char pad00[0x38];
    Element_140574BC0* pFirst;              // 0x38
    Element_140574BC0* pLast;               // 0x40
};

void sub_000000014057CA60(Element_140574BC0* pElement); // 0x000000014057CA60

// 0x0000000140574BC0
void sub_0000000140574BC0(Object_140574BC0* pThis)
{
    Element_140574BC0* pLast = pThis->pLast;
    Element_140574BC0* pFirst = pThis->pFirst;
    for (; pFirst != pLast; ++pFirst)
        sub_000000014057CA60(pFirst);
    pThis->pLast = pThis->pFirst;
}
