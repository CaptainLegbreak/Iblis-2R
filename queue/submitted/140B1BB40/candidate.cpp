int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400649E0

// 0x0000000140B1BB40
long long sub_0000000140B1BB40(const char* szDirectory, char* szBuffer, unsigned long long nBufferSize, unsigned long long nIndex, unsigned long long nKey)
{
	return sub_00000001400649E0(szBuffer, (void*)nBufferSize, "%s/%02llu-%08llx.data", szDirectory, nIndex, nKey);
}
