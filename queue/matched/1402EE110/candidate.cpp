struct Name_1402EE110
{
	char szName[0x59];
};

struct Table_1402EE110
{
	char pad00[0x4C];
	Name_1402EE110 aNames[1];   // +0x4C
};

void sub_00000001402ED5E0(void* pContext, Name_1402EE110* pName, const char* szText, int nFlags);   // 0x00000001402ED5E0

// 0x00000001402EE110
void sub_00000001402EE110(void* pContext, const char* szText, Table_1402EE110* pTable, int nIndex, int nUnused, int nFlags)
{
	if (pTable && szText && *szText)
	{
		sub_00000001402ED5E0(pContext, &pTable->aNames[nIndex], szText, nFlags);
	}
}
