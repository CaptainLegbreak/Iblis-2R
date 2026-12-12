struct Range_0000000140ACEA60
{
	char aPad00[0x10];
	unsigned short nMin;            // +0x10
	char aPad12[0x6];
	unsigned short nMax;            // +0x18
};

struct Owner_0000000140ACEA60
{
	void* pUnknown;                 // +0x00
	Range_0000000140ACEA60* pRange; // +0x08
};

unsigned short sub_0000000140ACE010(Range_0000000140ACEA60* pRange);   // 0x0000000140ACE010

// 0x0000000140ACEA60
int sub_0000000140ACEA60(Owner_0000000140ACEA60* pOwner)
{
	Range_0000000140ACEA60* pRange = pOwner->pRange;
	unsigned short nValue = sub_0000000140ACE010(pRange);
	if (nValue < pRange->nMin || nValue >= pRange->nMax)
	{
		return 1;
	}
	return 0;
}
