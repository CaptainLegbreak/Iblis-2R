
// 0x000000014074FFD0
#include <cstring>

unsigned long long sub_000000014074FFD0(char* pDest, const char* pSource)
{
	unsigned long long nLength = strlen(pSource);
	unsigned long long nCopy = nLength < 0x7FF ? nLength : 0x7FF;
	memcpy(pDest, pSource, nCopy);
	pDest[nCopy] = 0;
	return nLength;
}
