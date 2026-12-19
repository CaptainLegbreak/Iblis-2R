extern "C" unsigned long long strlen(const char* szString);
#pragma intrinsic(strlen)

struct StringList_140AE8620
{
	const char* pStrings;   // +0x00, null-separated, ends with an empty string
};

struct Owner_140AE8620
{
	char pad00[0x08];
	StringList_140AE8620* pList;   // +0x08

	int CountStrings();
};

// 0x0000000140AE8620
int Owner_140AE8620::CountStrings()
{
	const char* pString = pList->pStrings;
	int nCount = 0;
	while (*pString)
	{
		++nCount;
		pString += strlen(pString) + 1;
	}
	return nCount;
}
