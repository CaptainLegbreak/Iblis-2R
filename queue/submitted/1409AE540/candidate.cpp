union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Color_1409AE540
{
	float a[4];
};

struct Entry_1409AE540
{
	int nId;                                // 0x00
	Color_1409AE540 tValue;                 // 0x04
	char aUnknown14[0x14];
};

struct Table_1409AE540
{
	char aUnknown00[0x30];
	Entry_1409AE540* pEntries;              // 0x30
	unsigned int nEntries;                  // 0x38
};

static Entry_1409AE540* Find_1409AE540(Table_1409AE540* pTable, int nId)
{
	for (unsigned int i = 0; i < pTable->nEntries; i++)
	{
		if (nId == pTable->pEntries[i].nId)
			return &pTable->pEntries[i];
	}
	return 0;
}

static Color_1409AE540 Get_1409AE540(Table_1409AE540* pTable, int nId)
{
	Entry_1409AE540* pEntry = Find_1409AE540(pTable, nId);
	return pEntry ? pEntry->tValue : Color_1409AE540{};
}
// The four floats stored under the id, or zeros when the table has no such entry.
// 0x00000001409AE540
__m128 sub_00000001409AE540(Table_1409AE540* pTable, int nId)
{
	Color_1409AE540 tColor = Get_1409AE540(pTable, nId);
	return _mm_loadu_ps(tColor.a);
}
