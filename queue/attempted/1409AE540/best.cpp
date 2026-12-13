union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Entry_1409AE540
{
	int nId;                                // 0x00
	float aValue[4];                        // 0x04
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
		Entry_1409AE540* pEntry = &pTable->pEntries[i];
		if (pEntry->nId == nId)
			return pEntry;
	}
	return 0;
}

// The four floats stored under the id, or zeros when the table has no such entry.
// 0x00000001409AE540
__m128 sub_00000001409AE540(Table_1409AE540* pTable, int nId)
{
	unsigned char aBuffer[16];
	Entry_1409AE540* pEntry = Find_1409AE540(pTable, nId);
	if (pEntry)
		_mm_storeu_ps((float*)aBuffer, _mm_loadu_ps(pEntry->aValue));
	else
		_mm_storeu_ps((float*)aBuffer, _mm_setzero_ps());
	return _mm_loadu_ps((const float*)aBuffer);
}
