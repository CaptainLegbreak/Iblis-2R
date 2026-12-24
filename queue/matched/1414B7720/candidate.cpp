struct Entry_1414B7720
{
	char pad00[0x64];
	int nValue;   // +0x64
};

Entry_1414B7720* sub_00000001414B14C0(void* pOwner, int nFlags);   // 0x00000001414B14C0

// 0x00000001414B7720
int sub_00000001414B7720(void* pOwner, int* pValue)
{
	Entry_1414B7720* pEntry = sub_00000001414B14C0(pOwner, 0);
	if (pEntry)
	{
		*pValue = pEntry->nValue;
		return 0;
	}
	return 0x8001002D;
}
