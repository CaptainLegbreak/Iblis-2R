struct Element_1405A02E0
{
	long long nValues[7];   // 0x38 bytes
};

struct Array_1405A02E0
{
	char pad00[0x38];
	Element_1405A02E0* pBegin;   // +0x38
	Element_1405A02E0* pEnd;     // +0x40

	void RemoveAtSwap(unsigned long long nIndex);
};

// 0x00000001405A02E0
void Array_1405A02E0::RemoveAtSwap(unsigned long long nIndex)
{
	Element_1405A02E0 tLast = pEnd[-1];
	pBegin[nIndex] = tLast;
	--pEnd;
}
