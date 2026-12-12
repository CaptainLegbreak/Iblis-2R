struct Element_140532B90
{
	int nValues[11];   // 0x2C bytes
};

struct Array_140532B90
{
	char pad00[0x38];
	Element_140532B90* pBegin;   // +0x38
	Element_140532B90* pEnd;     // +0x40

	void RemoveAtSwap(unsigned long long nIndex);
};

// 0x0000000140532B90
void Array_140532B90::RemoveAtSwap(unsigned long long nIndex)
{
	Element_140532B90 tLast = pEnd[-1];
	pBegin[nIndex] = tLast;
	--pEnd;
}
