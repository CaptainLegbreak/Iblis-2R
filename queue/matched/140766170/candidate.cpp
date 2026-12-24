struct sub_0000000140766170_List
{
    void* pHeader;
    void* pEntries[9];
    unsigned char nPad[2];
    unsigned char nCount;
};

// 0x0000000140766170
void sub_0000000140766170(sub_0000000140766170_List* pList, void* pEntry)
{
    pList->pEntries[pList->nCount] = pEntry;
    ++pList->nCount;
}
