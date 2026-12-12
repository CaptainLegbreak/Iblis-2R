struct sub_00000001407D7290_List
{
    void* pHeader;
    void* pEntries[9];
    unsigned char nPad[2];
    unsigned char nCount;
};

// 0x00000001407D7290
void sub_00000001407D7290(sub_00000001407D7290_List* pList, void* pEntry)
{
    pList->pEntries[pList->nCount] = pEntry;
    ++pList->nCount;
}
