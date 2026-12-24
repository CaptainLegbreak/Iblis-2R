struct sub_0000000140F2A740_Entry
{
    void* pValue;
    void* pExtra;
};

void sub_0000000140F2AA80(void* pTable, void* pValue); // 0x0000000140F2AA80
void sub_0000000140F2AFB0(void* pTable, int nMode); // 0x0000000140F2AFB0

// 0x0000000140F2A740
bool sub_0000000140F2A740(void* pTable)
{
    sub_0000000140F2A740_Entry* pEntry = (sub_0000000140F2A740_Entry*)(((unsigned long long)pTable + 0x19B) & ~7ull);
    for (long long n = 0x81; n != 0; --n)
    {
        if (pEntry->pValue)
            sub_0000000140F2AA80(pTable, pEntry->pValue);
        ++pEntry;
    }
    sub_0000000140F2AFB0(pTable, 0);
    return true;
}
