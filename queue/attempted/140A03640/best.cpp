inline int Compare_140A03640(unsigned int nA, unsigned int nB)
{
	if (nA == nB)
	{
		return 0;
	}
	return nA > nB ? 1 : -1;
}

// 0x0000000140A03640
int sub_0000000140A03640(const unsigned int* pA, const unsigned int* pB)
{
	unsigned int nA = *pA;
	unsigned int nB = *pB;
	if ((nA & 0x7FFFFFFF) != (nB & 0x7FFFFFFF))
	{
		return Compare_140A03640(nA & 0x7FFFFFFF, nB & 0x7FFFFFFF);
	}
	return Compare_140A03640(nA, nB);
}
