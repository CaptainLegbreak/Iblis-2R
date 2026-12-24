struct Name_1402A6300
{
	char szName[0x59];
};

struct Table_1402A6300
{
	char pad00[0x4C];
	Name_1402A6300 aNames[1];   // +0x4C
};

void sub_00000001402A57D0(void* pContext, Name_1402A6300* pName, const char* szText, int nFlags);   // 0x00000001402A57D0

// 0x00000001402A6300
void sub_00000001402A6300(void* pContext, const char* szText, Table_1402A6300* pTable, int nIndex, int nUnused, int nFlags)
{
	if (pTable && szText && *szText)
	{
		sub_00000001402A57D0(pContext, &pTable->aNames[nIndex], szText, nFlags);
	}
}
