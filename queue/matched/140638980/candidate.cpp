struct alignas(16) Element_140638980
{
    float aValues[28];                      // 0x00
};

struct Container_140638980
{
    unsigned char pad00[0x38];              // 0x00
    Element_140638980* pBegin;              // 0x38
    Element_140638980* pEnd;                // 0x40
};

// 0x0000000140638980
void sub_0000000140638980(Container_140638980* pContainer, unsigned long long nIndex)
{
    const Element_140638980 tLast = pContainer->pEnd[-1];
    pContainer->pBegin[nIndex] = tLast;
    --pContainer->pEnd;
}
