struct sub_0000000140FAEA70_Entry
{
    void* pValue;
    void* pExtra;
};

void sub_0000000140FAEDB0(void* pTable, void* pValue); // 0x0000000140FAEDB0
void sub_0000000140FAF2E0(void* pTable, int nMode); // 0x0000000140FAF2E0

// 0x0000000140FAEA70
bool sub_0000000140FAEA70(void* pTable)
{
    sub_0000000140FAEA70_Entry* pEntry = (sub_0000000140FAEA70_Entry*)(((unsigned long long)pTable + 0x19B) & ~7ull);
    for (long long n = 0x81; n != 0; --n)
    {
        if (pEntry->pValue)
            sub_0000000140FAEDB0(pTable, pEntry->pValue);
        ++pEntry;
    }
    sub_0000000140FAF2E0(pTable, 0);
    return true;
}
