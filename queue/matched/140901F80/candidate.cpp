// 0x0000000140901F80  finds the entry with key nKey in a sorted, self-relative table of 0x2C-byte entries
// (binary search; returns the end of the table when the key is missing)

struct sub_0000000140901F80_Entry
{
    unsigned int nKey;    // 0x00
    char _unk0x04[0x28];
};

struct sub_0000000140901F80_Table
{
    unsigned int nCount;  // 0x00
    int nOffset;          // 0x04  entries start here + nOffset
};

// 0x0000000140901F80
sub_0000000140901F80_Entry* sub_0000000140901F80(sub_0000000140901F80_Table* pTable, unsigned int nKey)
{
    sub_0000000140901F80_Entry* pFirst = (sub_0000000140901F80_Entry*)((char*)&pTable->nOffset + pTable->nOffset);
    sub_0000000140901F80_Entry* pEnd = (sub_0000000140901F80_Entry*)((char*)&pTable->nOffset + (pTable->nCount * sizeof(sub_0000000140901F80_Entry) + pTable->nOffset));
    sub_0000000140901F80_Entry* pLast = pEnd;
    while (pFirst != pLast)
    {
        sub_0000000140901F80_Entry* pMid = pFirst + (pLast - pFirst) / 2;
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
