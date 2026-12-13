struct Entry_141545D60
{
	char pad00[0x64];
	int nValue;   // +0x64
};

Entry_141545D60* sub_000000014153FB00(void* pOwner, int nFlags);   // 0x000000014153FB00

// 0x0000000141545D60
int sub_0000000141545D60(void* pOwner, int* pValue)
{
	Entry_141545D60* pEntry = sub_000000014153FB00(pOwner, 0);
	if (pEntry)
	{
		*pValue = pEntry->nValue;
		return 0;
	}
	return 0x8001002D;
}
