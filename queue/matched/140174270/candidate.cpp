struct Element_141523130
{
	unsigned long long nKey;   // 0x00
	char aData[0x20];          // 0x08
};

struct Array_141523130
{
	Element_141523130* pData;     // 0x00
	unsigned long long nCount;  // 0x08
	long long nCapacity;        // 0x10
};

extern Array_141523130 g_0000000141D25770;   // 0x0000000141D25770

// The first entry of the sorted global table whose key is not below *pKey (lower_bound).
// 0x0000000140174270
Element_141523130* sub_0000000140174270(void* pUnused, const unsigned long long* pKey)
{
	Element_141523130* pFirst = g_0000000141D25770.pData;
	Element_141523130* pLast = pFirst + g_0000000141D25770.nCount;
	while (pFirst != pLast)
	{
		Element_141523130* pMiddle = pFirst + (pLast - pFirst) / 2;
		if (pMiddle->nKey < *pKey)
			pFirst = pMiddle + 1;
		else
			pLast = pMiddle;
	}
	return pFirst;
}
