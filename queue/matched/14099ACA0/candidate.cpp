// 0x000000014099ACA0
int sub_000000014099ACA0(void* pUnused, int nOffset, int nSize)
{
	if (nOffset >= 0)
	{
		int nEnd = (nOffset + nSize) & ~63;
		return nEnd < -32 ? 32 : nEnd + 32;
	}
	int nValue = -32 - ((nSize - nOffset) & ~63);
	return nValue > 0 ? -32 : nValue;
}
