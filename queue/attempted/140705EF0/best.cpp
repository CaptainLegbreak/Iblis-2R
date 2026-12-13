void sub_00000001402A5050(void* pTo, void* pFrom);   // 0x00000001402A5050
void sub_0000000140705870(void* pDest, const void* pSource);   // 0x0000000140705870

struct Element_0000000140705EF0
{
    char aFirst[0xB8];                      // 0x00
    char aSecond[0x18];                     // 0xB8
    unsigned char nFlag;                    // 0xD0
    char unk0xD1[0xD8 - 0xD1];

    Element_0000000140705EF0& operator=(const Element_0000000140705EF0& other)
    {
        sub_00000001402A5050(aFirst, (void*)other.aFirst);
        sub_0000000140705870(aSecond, other.aSecond);
        nFlag = other.nFlag;
        return *this;
    }
};

// 0x0000000140705EF0
Element_0000000140705EF0* sub_0000000140705EF0(const Element_0000000140705EF0* pFirst, const Element_0000000140705EF0* pLast, Element_0000000140705EF0* pDest)
{
    Element_0000000140705EF0* pOut = pDest;
    for (; pFirst != pLast; ++pFirst, ++pOut)
        *pOut = *pFirst;
    return pOut;
}
