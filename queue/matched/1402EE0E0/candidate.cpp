struct D2Entry1402EE0E0Strc
{
    char aData[8];                      // 0x00
};

struct D2Table1402EE0E0Strc
{
    char pad0x00[0x14];
    D2Entry1402EE0E0Strc aEntries[1];   // 0x14
};

void sub_00000001402ECE70(void* pObject, D2Entry1402EE0E0Strc* pEntry, const char* szText);   // 0x00000001402ECE70

// 0x00000001402EE0E0
void sub_00000001402EE0E0(void* pObject, const char* szText, D2Table1402EE0E0Strc* pTable, int nIndex)
{
    if (pTable && szText && *szText)
    {
        sub_00000001402ECE70(pObject, &pTable->aEntries[nIndex], szText);
    }
}
