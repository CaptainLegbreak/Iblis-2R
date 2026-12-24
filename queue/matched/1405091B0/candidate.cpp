struct Element_1405091B0 { char _unk0x00[0x20]; };
void sub_00000001404D6EC0(Element_1405091B0* pElement);   // 0x00000001404D6EC0

struct Owner_1405091B0
{
    char _unk0x00[0x38];
    Element_1405091B0* pFirst;   // 0x38
    Element_1405091B0* pLast;    // 0x40
};

// Clears a vector of 0x20-byte elements.
// 0x00000001405091B0
void sub_00000001405091B0(Owner_1405091B0* pThis)
{
    Element_1405091B0* pLast = pThis->pLast;
    for (Element_1405091B0* p = pThis->pFirst; p != pLast; ++p)
        sub_00000001404D6EC0(p);
    pThis->pLast = pThis->pFirst;
}
