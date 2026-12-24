
#include <cstring>

struct StringList_140A6E890
{
	const char* pStrings;   // +0x00, null-separated, ends with an empty string
};

struct Owner_140A6E890
{
	char pad00[0x08];
	StringList_140A6E890* pList;   // +0x08

	int CountStrings();
};

// 0x0000000140A6E890
int Owner_140A6E890::CountStrings()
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
