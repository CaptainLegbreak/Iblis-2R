// Constructor of a container record with inline storage right after the header. The capacity's top bit marks
// inline storage; six elements fit.
struct InlineBufferStrc
{
	bool bFlag0;                        // +0x00
	bool bFlag1;                        // +0x01
	int nUnk04;                         // +0x04
	void* pData;                        // +0x08
	unsigned long long nCount;          // +0x10
	unsigned long long nCapacity;       // +0x18
	char aInline[1];                    // +0x20
};

// 0x00000001402C81A0
InlineBufferStrc* sub_00000001402C81A0(InlineBufferStrc* pBuffer)
{
	pBuffer->bFlag0 = false;
	pBuffer->bFlag1 = false;
	pBuffer->nUnk04 = 0;
	pBuffer->nCount = 0;
	pBuffer->pData = pBuffer->aInline;
	pBuffer->nCapacity = 0x8000000000000006ull;
	return pBuffer;
}
