struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};

struct Child_141292DA0;

struct Message_141292DA0
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;                     // 0x14
    Child_141292DA0* pChild;             // 0x18 (field 1)
    unsigned long long* pValues;         // 0x20 (repeated field 2)
    int nValues;                         // 0x28
};

extern Message_141292DA0* g_0000000141E103D0;   // 0x0000000141E103D0
int sub_0000000141295F70(Child_141292DA0* pChild);   // 0x0000000141295F70
int sub_0000000140A6BCC0(unsigned long long nValue);   // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// 0x0000000141292DA0
int sub_0000000141292DA0(Message_141292DA0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 1)
    {
        Child_141292DA0* pChild = pThis->pChild ? pThis->pChild : g_0000000141E103D0->pChild;
        nTotal = 1 + sub_0000000141295F70(pChild);
    }
    int nData = 0;
    int nCount = pThis->nValues;
    for (int i = 0; i < nCount; ++i)
        nData += sub_0000000140A6BCC0(pThis->pValues[i]);
    nTotal += nCount + nData;
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nTotal += sub_0000000140A6CFB0(&pThis->pUnknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
