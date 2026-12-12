// 0x0000000140A0D8B0
int sub_0000000140A0D8B0(void* pUnused, int nOffset, int nSize)
{
	if (nOffset >= 0)
	{
		int nEnd = (nOffset + nSize) & ~63;
		return nEnd < -32 ? 32 : nEnd + 32;
	}
	int nValue = -32 - ((nSize - nOffset) & ~63);
	return nValue > 0 ? -32 : nValue;
}
