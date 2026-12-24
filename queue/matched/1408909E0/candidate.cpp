// 0x00000001408909E0  finds the entry with key nKey in a sorted, self-relative table of 0x2C-byte entries
// (binary search; returns the end of the table when the key is missing)

struct sub_00000001408909E0_Entry
{
    unsigned int nKey;    // 0x00
    char _unk0x04[0x28];
};

struct sub_00000001408909E0_Table
{
    unsigned int nCount;  // 0x00
    int nOffset;          // 0x04  entries start here + nOffset
};

// 0x00000001408909E0
sub_00000001408909E0_Entry* sub_00000001408909E0(sub_00000001408909E0_Table* pTable, unsigned int nKey)
{
    sub_00000001408909E0_Entry* pFirst = (sub_00000001408909E0_Entry*)((char*)&pTable->nOffset + pTable->nOffset);
    sub_00000001408909E0_Entry* pEnd = (sub_00000001408909E0_Entry*)((char*)&pTable->nOffset + (pTable->nCount * sizeof(sub_00000001408909E0_Entry) + pTable->nOffset));
    sub_00000001408909E0_Entry* pLast = pEnd;
    while (pFirst != pLast)
    {
        sub_00000001408909E0_Entry* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
        {
            pFirst = pMid + 1;
        }
        else
        {
            pLast = pMid;
        }
    }
    return pFirst->nKey == nKey ? pFirst : pEnd;
}
