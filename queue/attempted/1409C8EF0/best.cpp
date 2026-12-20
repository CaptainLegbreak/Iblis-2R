// Move-constructs [pFirst, pLast) into raw storage at pDest (0x58-byte elements: a pointer and a three-pointer
// buffer taken over, three ints copied, and a callback slot moved by 0x14008F8C0); returns the end of the
// destination.
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Element_00000001409C8EF0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    unsigned long long aCallback[5];        // 0x30
};

// 0x00000001409C8EF0
Element_00000001409C8EF0* sub_00000001409C8EF0(Element_00000001409C8EF0* pFirst, Element_00000001409C8EF0* pLast, Element_00000001409C8EF0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->p00 = pFirst->p00;
        pFirst->p00 = 0;
        pDest->p08 = pFirst->p08;
        pDest->p10 = pFirst->p10;
        pFirst->p08 = 0;
        pFirst->p10 = 0;
        pDest->p18 = pFirst->p18;
        pFirst->p18 = 0;
        pDest->n20 = pFirst->n20;
        pDest->n24 = pFirst->n24;
        pDest->n28 = pFirst->n28;
        pDest->aCallback[0] = 1;
        sub_000000014008F8C0(pDest->aCallback, pFirst->aCallback);
    }
    return pDest;
}
