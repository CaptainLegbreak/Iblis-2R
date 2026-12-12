struct List_000000014084CF40 { char pad0[0x30]; void** pItems; unsigned long long nCount; };
void sub_0000000140980F80(List_000000014084CF40* pList, void* pItem);   // 0x0000000140980F80

// 0x000000014084CF40
bool sub_000000014084CF40(List_000000014084CF40* pList, void* const* ppItem)
{
    void** pEnd = pList->pItems + pList->nCount;
    for (void** pIter = pList->pItems; pIter != pEnd; ++pIter)
    {
        if (*pIter == *ppItem)
        {
            sub_0000000140980F80(pList, *ppItem);
            return true;
        }
    }
    return true;
}
