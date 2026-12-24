// 0x000000014052FDB0: removes element nIndex by moving the last element into its place.

struct Element_14052FDB0
{
    int nValues[27];
};

struct Array_14052FDB0
{
    char pad00[0x38];
    Element_14052FDB0* pData;   // 0x38
    Element_14052FDB0* pEnd;    // 0x40
};

// 0x000000014052FDB0
void sub_000000014052FDB0(Array_14052FDB0* pThis, unsigned long long nIndex)
{
    Element_14052FDB0 tLast = pThis->pEnd[-1];
    pThis->pData[nIndex] = tLast;
    --pThis->pEnd;
}
