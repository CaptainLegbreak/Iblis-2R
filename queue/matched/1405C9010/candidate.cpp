struct alignas(16) Element_1405C9010
{
    float aValues[28];                      // 0x00
};

struct Container_1405C9010
{
    unsigned char pad00[0x38];              // 0x00
    Element_1405C9010* pBegin;              // 0x38
    Element_1405C9010* pEnd;                // 0x40
};

// 0x00000001405C9010
void sub_00000001405C9010(Container_1405C9010* pContainer, unsigned long long nIndex)
{
    const Element_1405C9010 tLast = pContainer->pEnd[-1];
    pContainer->pBegin[nIndex] = tLast;
    --pContainer->pEnd;
}
