extern "C" unsigned long long __cdecl strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

// 0x00000001407C0800
unsigned long long sub_00000001407C0800(char* pDest, const char* pSource)
{
	unsigned long long nLength = strlen(pSource);
	unsigned long long nCopy = nLength < 0x7FF ? nLength : 0x7FF;
	memcpy(pDest, pSource, nCopy);
	pDest[nCopy] = 0;
	return nLength;
}
