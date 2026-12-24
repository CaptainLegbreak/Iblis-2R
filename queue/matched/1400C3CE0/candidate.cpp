struct List_1400C3CE0 { List_1400C3CE0* pNext; List_1400C3CE0* pPrev; unsigned long long nCount; };

// 0x00000001400C3CE0
List_1400C3CE0* sub_00000001400C3CE0(List_1400C3CE0* pThis)
{
    pThis->pNext = pThis;
    pThis->pPrev = pThis;
    pThis->nCount = 0;
    return pThis;
}
