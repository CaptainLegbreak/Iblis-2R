struct Element_140575C40 { char _unk0x00[0x20]; };
void sub_0000000140085E30(Element_140575C40* pElement);   // 0x0000000140085E30
// iblis: differs the destructor reads only its object; the four-argument declarations come from other call sites

struct Owner_140575C40
{
    char _unk0x00[0x38];
    Element_140575C40* pFirst;   // 0x38
    Element_140575C40* pLast;    // 0x40
};

// Clears a vector of 0x20-byte elements.
// 0x0000000140575C40
void sub_0000000140575C40(Owner_140575C40* pThis)
{
    Element_140575C40* pLast = pThis->pLast;
    for (Element_140575C40* p = pThis->pFirst; p != pLast; ++p)
        sub_0000000140085E30(p);
    pThis->pLast = pThis->pFirst;
}
