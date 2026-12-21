struct Element_1405B6FD0;

struct Element_1408C19A0
{
    int n00;                                    // 0x00
    char pad04[4];
    char t08[0x58];                             // 0x08
    void* p60;                                  // 0x60
    void* p68;                                  // 0x68
};

void Inner_14051EDB0(void* pDst, const void* pSrc);   // 0x000000014051EDB0
void sub_00000001405B6FD0(Element_1405B6FD0* pFirst, Element_1405B6FD0* pLast);   // 0x00000001405B6FD0

// 0x00000001408C19A0
Element_1408C19A0* sub_00000001408C19A0(void* pUnused, Element_1408C19A0* pFirst, Element_1408C19A0* pLast, Element_1408C19A0* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
    {
        pOut->n00 = pFirst->n00;
        Inner_14051EDB0(&pOut->t08, &pFirst->t08);
        pOut->p60 = pFirst->p60;
        pOut->p68 = pFirst->p68;
        pFirst->p68 = nullptr;
    }
    sub_00000001405B6FD0((Element_1405B6FD0*)pOut, (Element_1405B6FD0*)pOut);
    return pOut;
}
