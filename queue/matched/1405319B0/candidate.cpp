struct Element_1405319B0
{
	long long nValues[7];   // 0x38 bytes
};

struct Array_1405319B0
{
	char pad00[0x38];
	Element_1405319B0* pBegin;   // +0x38
	Element_1405319B0* pEnd;     // +0x40

	void RemoveAtSwap(unsigned long long nIndex);
};

// 0x00000001405319B0
void Array_1405319B0::RemoveAtSwap(unsigned long long nIndex)
{
	Element_1405319B0 tLast = pEnd[-1];
	pBegin[nIndex] = tLast;
	--pEnd;
}
