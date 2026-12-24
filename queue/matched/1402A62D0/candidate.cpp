struct D2Entry1402A62D0Strc
{
    char aData[8];                      // 0x00
};

struct D2Table1402EE0E0Strc
{
    char pad0x00[0x14];
    D2Entry1402A62D0Strc aEntries[1];   // 0x14
};

void sub_00000001402A5060(void* pObject, D2Entry1402A62D0Strc* pEntry, const char* szText);   // 0x00000001402A5060

// 0x00000001402A62D0
void sub_00000001402A62D0(void* pObject, const char* szText, D2Table1402EE0E0Strc* pTable, int nIndex)
{
    if (pTable && szText && *szText)
    {
        sub_00000001402A5060(pObject, &pTable->aEntries[nIndex], szText);
    }
}
