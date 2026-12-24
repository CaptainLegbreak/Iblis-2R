struct Entry_140508680
{
	unsigned long long a[5];
};

struct Array_140508680
{
	char pad00[0x38];
	Entry_140508680* pBegin;   // +0x38
	Entry_140508680* pEnd;     // +0x40

	void RemoveSwap(unsigned long long nIndex);
};

// 0x0000000140508680
void Array_140508680::RemoveSwap(unsigned long long nIndex)
{
	Entry_140508680 tLast = pEnd[-1];
	pBegin[nIndex] = tLast;
	--pEnd;
}
