struct Item_140EFF120
{
    unsigned char a[8];
};

void sub_00000001407E6130(Item_140EFF120* pItems, unsigned int nFirst, unsigned int nEnd);   // 0x00000001407E6130
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Array_140EFF120
{
    Item_140EFF120* pItems;     // 0x00
    unsigned int nCount;        // 0x08
};

// 0x0000000140EFF120
void sub_0000000140EFF120(Array_140EFF120* pThis, unsigned int nIndex)
{
    unsigned int nLast = pThis->nCount - 1;
    sub_00000001407E6130(pThis->pItems, nIndex, nIndex + 1);
    pThis->nCount = nLast;
    if (nIndex != nLast)
    {
        Item_140EFF120* pItems = pThis->pItems;
        Item_140EFF120& tDst = pItems[nIndex];
        const Item_140EFF120& tSrc = pItems[nLast];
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
