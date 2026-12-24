struct Element_1404C42F0
{
	int nValues[11];   // 0x2C bytes
};

struct Array_1404C42F0
{
	char pad00[0x38];
	Element_1404C42F0* pBegin;   // +0x38
	Element_1404C42F0* pEnd;     // +0x40

	void RemoveAtSwap(unsigned long long nIndex);
};

// 0x00000001404C42F0
void Array_1404C42F0::RemoveAtSwap(unsigned long long nIndex)
{
	Element_1404C42F0 tLast = pEnd[-1];
	pBegin[nIndex] = tLast;
	--pEnd;
}
