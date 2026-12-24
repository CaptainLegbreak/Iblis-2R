struct Item_140E7ADF0
{
    unsigned char a[8];
};

void sub_0000000140775010(Item_140E7ADF0* pItems, unsigned int nFirst, unsigned int nEnd);   // 0x0000000140775010
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Array_140E7ADF0
{
    Item_140E7ADF0* pItems;     // 0x00
    unsigned int nCount;        // 0x08
};

// 0x0000000140E7ADF0
void sub_0000000140E7ADF0(Array_140E7ADF0* pThis, unsigned int nIndex)
{
    unsigned int nLast = pThis->nCount - 1;
    sub_0000000140775010(pThis->pItems, nIndex, nIndex + 1);
    pThis->nCount = nLast;
    if (nIndex != nLast)
    {
        Item_140E7ADF0* pItems = pThis->pItems;
        Item_140E7ADF0& tDst = pItems[nIndex];
        const Item_140E7ADF0& tSrc = pItems[nLast];
        tDst.a[0] = tSrc.a[0];
        tDst.a[1] = tSrc.a[1];
        tDst.a[2] = tSrc.a[2];
        tDst.a[3] = tSrc.a[3];
        tDst.a[4] = tSrc.a[4];
        tDst.a[5] = tSrc.a[5];
        tDst.a[6] = tSrc.a[6];
        tDst.a[7] = tSrc.a[7];
    }
}
