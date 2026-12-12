struct Entry_140577090
{
	unsigned long long a[5];
};

struct Array_140577090
{
	char pad00[0x38];
	Entry_140577090* pBegin;   // +0x38
	Entry_140577090* pEnd;     // +0x40

	void RemoveSwap(unsigned long long nIndex);
};

// 0x0000000140577090
void Array_140577090::RemoveSwap(unsigned long long nIndex)
{
	Entry_140577090 tLast = pEnd[-1];
	pBegin[nIndex] = tLast;
	--pEnd;
}
