struct List_00000001407DBE00 { char pad0[0x30]; void** pItems; unsigned long long nCount; };
void sub_000000014090E3E0(List_00000001407DBE00* pList, void* pItem);   // 0x000000014090E3E0

// 0x00000001407DBE00
bool sub_00000001407DBE00(List_00000001407DBE00* pList, void* const* ppItem)
{
    void** pEnd = pList->pItems + pList->nCount;
    for (void** pIter = pList->pItems; pIter != pEnd; ++pIter)
    {
        if (*pIter == *ppItem)
        {
            sub_000000014090E3E0(pList, *ppItem);
            return true;
        }
    }
    return true;
}
