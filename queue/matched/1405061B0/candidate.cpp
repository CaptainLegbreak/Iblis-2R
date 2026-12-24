struct Element_1405061B0 { char aData[0xD8]; };

struct Object_1405061B0
{
    char pad00[0x38];
    Element_1405061B0* pFirst;              // 0x38
    Element_1405061B0* pLast;               // 0x40
};

void sub_000000014050E050(Element_1405061B0* pElement); // 0x000000014050E050

// 0x00000001405061B0
void sub_00000001405061B0(Object_1405061B0* pThis)
{
    Element_1405061B0* pLast = pThis->pLast;
    Element_1405061B0* pFirst = pThis->pFirst;
    for (; pFirst != pLast; ++pFirst)
        sub_000000014050E050(pFirst);
    pThis->pLast = pThis->pFirst;
}
