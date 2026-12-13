struct Element_1415B18B0
{
	unsigned long long nKey;   // 0x00
	char aData[0x20];          // 0x08
};

struct Array_1415B18B0
{
	Element_1415B18B0* pData;     // 0x00
	unsigned long long nCount;  // 0x08
	long long nCapacity;        // 0x10
};

extern Array_1415B18B0 g_0000000141E149F0;   // 0x0000000141E149F0

// The first entry of the sorted global table whose key is not below *pKey (lower_bound).
// 0x00000001401B1BC0
Element_1415B18B0* sub_00000001401B1BC0(void* pUnused, const unsigned long long* pKey)
{
	Element_1415B18B0* pFirst = g_0000000141E149F0.pData;
	Element_1415B18B0* pLast = pFirst + g_0000000141E149F0.nCount;
	while (pFirst != pLast)
	{
		Element_1415B18B0* pMiddle = pFirst + (pLast - pFirst) / 2;
		if (pMiddle->nKey < *pKey)
			pFirst = pMiddle + 1;
		else
			pLast = pMiddle;
	}
	return pFirst;
}
