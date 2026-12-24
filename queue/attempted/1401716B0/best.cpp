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

Element_141523130* sub_0000000140174D70(Element_141523130* pThis, Element_141523130* pOther);   // 0x0000000140174D70
// iblis: differs same 0x28-byte table element, named after the global table's declaration
void sub_00000001401742E0(Element_141523130* pFirst, Element_141523130* pLast);   // 0x00000001401742E0
// iblis: differs same 0x28-byte table element, named after the global table's declaration

// 0x0000000140174270
__declspec(noinline) Element_141523130* sub_0000000140174270_impl(void* pUnused, const unsigned long long* pKey)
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


inline Element_141523130* sub_0000000140174270(void* pUnused, const unsigned long long* pKey) { return sub_0000000140174270_impl(pUnused, pKey); }
Element_141523130* sub_0000000140172B30(void* pUnused, Element_141523130* pWhere);   // 0x0000000140172B30

extern unsigned long long g_0000000141E0B608; // 0x0000000141E0B608

// A timed entry of the global table.
struct Timed_1401716B0
{
    unsigned long long nTime;               // 0x00
    char unk0x08[0x10 - 0x08];
    int nFrom;                              // 0x10
    int nTo;                                // 0x14
    float fDuration;                        // 0x18
    char unk0x1C[0x20 - 0x1C];
    long long nStart;                       // 0x20
};

// The value of the timed entry for the key, moved from its start to its end value over its duration; once it is
// over, the entry is removed and the end value returned. With no entry yet due, the default.
// 0x00000001401716B0
int sub_00000001401716B0(unsigned long long* pKey, int nDefault)
{
    Element_141523130* pEnd = g_0000000141D25770.pData + g_0000000141D25770.nCount;
    Element_141523130* pFound = sub_0000000140174270(pKey, pKey);
    if (pFound == pEnd || *pKey < pFound->nKey)
        return nDefault;
    Timed_1401716B0* pEntry = (Timed_1401716B0*)pFound;
    float fT = (float)(long long)(g_0000000141E0B608 - pEntry->nStart) / 1000000000.0f / pEntry->fDuration;
    if (fT >= 1.0f)
    {
        int nValue = pEntry->nTo;
        sub_0000000140172B30(nullptr, pFound);
        return nValue;
    }
    return (int)((float)pEntry->nFrom * (1.0f - fT) + (float)pEntry->nTo * fT);
}
