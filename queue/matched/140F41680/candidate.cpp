struct FloatCursor_0000000140F41680
{
	void* pUnused;                  // +0x00
	float* pCurrent;                // +0x08
	unsigned int nCount;            // +0x10
	unsigned int nStride;           // +0x14
	unsigned int nIndex;            // +0x18
};

// 0x0000000140F41680
float sub_0000000140F41680(FloatCursor_0000000140F41680* pCursor)
{
	++pCursor->nIndex;
	if (pCursor->nIndex > pCursor->nCount)
	{
		pCursor->pCurrent += pCursor->nStride;
		pCursor->nIndex = 1;
	}
	return *pCursor->pCurrent++;
}
