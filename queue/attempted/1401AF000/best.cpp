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

Element_1415B18B0* sub_00000001401B26C0(Element_1415B18B0* pThis, Element_1415B18B0* pOther);   // 0x00000001401B26C0
// iblis: differs same 0x28-byte table element, named after the global table's declaration
void sub_00000001401B1C30(Element_1415B18B0* pFirst, Element_1415B18B0* pLast);   // 0x00000001401B1C30
// iblis: differs same 0x28-byte table element, named after the global table's declaration

namespace
{
// 0x00000001401B1BC0
__declspec(noinline) Element_1415B18B0* sub_00000001401B1BC0_impl(void* pUnused, const unsigned long long* pKey)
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

// 0x00000001401B0480
__declspec(noinline) Element_1415B18B0* sub_00000001401B0480_impl(void* pUnused, Element_1415B18B0* pWhere)
{
    Element_1415B18B0* pDest = pWhere;
    Element_1415B18B0* pLast = g_0000000141E149F0.pData + g_0000000141E149F0.nCount;
    for (Element_1415B18B0* pSource = pWhere + 1; pSource != pLast; ++pDest, ++pSource)
        sub_00000001401B26C0(pDest, pSource);
    sub_00000001401B1C30(pDest, g_0000000141E149F0.pData + g_0000000141E149F0.nCount);
    --g_0000000141E149F0.nCount;
    return pWhere;
}
}

inline Element_1415B18B0* sub_00000001401B1BC0(void* pUnused, const unsigned long long* pKey) { return sub_00000001401B1BC0_impl(pUnused, pKey); }
inline Element_1415B18B0* sub_00000001401B0480(void* pUnused, Element_1415B18B0* pWhere) { return sub_00000001401B0480_impl(pUnused, pWhere); }

extern unsigned long long g_0000000141EFA878; // 0x0000000141EFA878

// A timed entry of the global table.
struct Timed_1401AF000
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
// 0x00000001401AF000
int sub_00000001401AF000(unsigned long long* pKey, int nDefault)
{
    Element_1415B18B0* pEnd = g_0000000141E149F0.pData + g_0000000141E149F0.nCount;
    Element_1415B18B0* pFound = sub_00000001401B1BC0(pKey, pKey);
    if (pFound == pEnd || *pKey < pFound->nKey)
        return nDefault;
    Timed_1401AF000* pEntry = (Timed_1401AF000*)pFound;
    float fT = (float)(long long)(g_0000000141EFA878 - pEntry->nStart) / 1000000000.0f / pEntry->fDuration;
    if (fT >= 1.0f)
    {
        int nValue = pEntry->nTo;
        sub_00000001401B0480(pKey, pFound);
        return nValue;
    }
    return (int)((float)pEntry->nFrom * (1.0f - fT) + (float)pEntry->nTo * fT);
}
