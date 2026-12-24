union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Color_14093B8F0
{
	float a[4];
};

struct Entry_14093B8F0
{
	int nId;                                // 0x00
	Color_14093B8F0 tValue;                 // 0x04
	char aUnknown14[0x14];
};

struct Table_14093B8F0
{
	char aUnknown00[0x30];
	Entry_14093B8F0* pEntries;              // 0x30
	unsigned int nEntries;                  // 0x38
};

static Entry_14093B8F0* Find_14093B8F0(Table_14093B8F0* pTable, int nId)
{
	for (unsigned int i = 0; i < pTable->nEntries; i++)
	{
		if (nId == pTable->pEntries[i].nId)
			return &pTable->pEntries[i];
	}
	return 0;
}

static Color_14093B8F0 Get_14093B8F0(Table_14093B8F0* pTable, int nId)
{
	Entry_14093B8F0* pEntry = Find_14093B8F0(pTable, nId);
	return pEntry ? pEntry->tValue : Color_14093B8F0{};
}
// The four floats stored under the id, or zeros when the table has no such entry.
// 0x000000014093B8F0
__m128 sub_000000014093B8F0(Table_14093B8F0* pTable, int nId)
{
	Color_14093B8F0 tColor = Get_14093B8F0(pTable, nId);
	return _mm_loadu_ps(tColor.a);
}
