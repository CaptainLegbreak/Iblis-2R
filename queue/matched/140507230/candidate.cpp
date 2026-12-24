struct Element_140507230 { char _unk0x00[0x20]; };
void Member_14006EFD0(Element_140507230* pElement);   // 0x0000000140077120
// iblis: differs the destructor reads only its object; the four-argument declarations come from other call sites

struct Owner_140507230
{
    char _unk0x00[0x38];
    Element_140507230* pFirst;   // 0x38
    Element_140507230* pLast;    // 0x40
};

// Clears a vector of 0x20-byte elements.
// 0x0000000140507230
void sub_0000000140507230(Owner_140507230* pThis)
{
    Element_140507230* pLast = pThis->pLast;
    for (Element_140507230* p = pThis->pFirst; p != pLast; ++p)
        Member_14006EFD0(p);
    pThis->pLast = pThis->pFirst;
}
