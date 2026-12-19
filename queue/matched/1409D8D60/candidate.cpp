void sub_00000001409D8830(void* pItem);   // 0x00000001409D8830

struct List_1409D8D60
{
    char _unk0x00[0x14];
    unsigned int nCount;                    // 0x14
    void* aItems[1];                        // 0x18
};

// Removes the item from the list, closing the gap, and releases it. Returns 0 on success, 0x21 for a null list and
// 0x22 when the item is not in the list.
// 0x00000001409D8D60
int sub_00000001409D8D60(List_1409D8D60* pList, void* pItem)
{
    if (!pList)
        return 0x21;
    if (pItem)
    {
        void** pp = pList->aItems;
        void** ppEnd = pp + pList->nCount;
        for (; pp < ppEnd; ++pp)
        {
            if (*pp == pItem)
            {
                --pList->nCount;
                --ppEnd;
                for (; pp < ppEnd; ++pp)
                    pp[0] = pp[1];
                *ppEnd = nullptr;
                sub_00000001409D8830(pItem);
                return 0;
            }
        }
    }
    return 0x22;
}
