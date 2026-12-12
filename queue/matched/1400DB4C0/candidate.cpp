struct List_1400DB4C0 { List_1400DB4C0* pNext; List_1400DB4C0* pPrev; unsigned long long nCount; };

// 0x00000001400DB4C0
List_1400DB4C0* sub_00000001400DB4C0(List_1400DB4C0* pThis)
{
    pThis->pNext = pThis;
    pThis->pPrev = pThis;
    pThis->nCount = 0;
    return pThis;
}
