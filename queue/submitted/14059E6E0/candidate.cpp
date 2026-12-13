// 0x000000014059E6E0: removes element nIndex by moving the last element into its place.

struct Element_14059E6E0
{
    int nValues[27];
};

struct Array_14059E6E0
{
    char pad00[0x38];
    Element_14059E6E0* pData;   // 0x38
    Element_14059E6E0* pEnd;    // 0x40
};

// 0x000000014059E6E0
void sub_000000014059E6E0(Array_14059E6E0* pThis, unsigned long long nIndex)
{
    Element_14059E6E0 tLast = pThis->pEnd[-1];
    pThis->pData[nIndex] = tLast;
    --pThis->pEnd;
}
