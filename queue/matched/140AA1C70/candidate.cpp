int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x000000014005FAE0

// 0x0000000140AA1C70
long long sub_0000000140AA1C70(const char* szDirectory, char* szBuffer, unsigned long long nBufferSize, unsigned long long nIndex, unsigned long long nKey)
{
	return sub_000000014005FAE0(szBuffer, (void*)nBufferSize, "%s/%02llu-%08llx.data", szDirectory, nIndex, nKey);
}
