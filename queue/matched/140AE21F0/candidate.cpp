struct Field_140AE21F0
{
	int nMode;          // +0x00
	unsigned int nBits; // +0x04
	int nShift;         // +0x08
};

// 0x0000000140AE21F0
unsigned int sub_0000000140AE21F0(const Field_140AE21F0* pField)
{
	unsigned int nMask;
	switch (pField->nMode)
	{
	case 0:
		nMask = 0xB11AE;
		break;
	case 2:
		nMask = 0x2A75631;
		break;
	default:
		nMask = 0;
		break;
	}
	return (pField->nBits & nMask) >> pField->nShift;
}
