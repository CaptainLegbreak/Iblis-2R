// Resets the object: clears its counters and empties its text buffer.

struct ResettableText
{
	char pad0[8];
	char* pText;          // +0x08
	unsigned long long nLength;   // +0x10
	char pad18[0x18];
	int nCount;           // +0x30
	unsigned long long aValues[4];   // +0x38
};

// 0x00000001413C7110
void sub_00000001413C7110(ResettableText* pThis)
{
	pThis->aValues[0] = 0;
	pThis->aValues[1] = 0;
	pThis->aValues[2] = 0;
	pThis->aValues[3] = 0;
	pThis->nCount = 0;
	pThis->pText[0] = 0;
	pThis->nLength = 0;
}
