struct Value_140F841A0
{
	unsigned int nKey;   // +0x00
	float fValue;        // +0x04
};

struct Values_140F841A0
{
	Value_140F841A0* pValues;   // +0x00
	unsigned int nCount;        // +0x08
};

struct Table_140F841A0
{
	char pad00[0x50];
	Values_140F841A0* pRows;   // +0x50
	unsigned int nRows;        // +0x58

	float GetValue(unsigned char nRow, unsigned char nKey) const;
};

// 0x0000000140F841A0
float Table_140F841A0::GetValue(unsigned char nRow, unsigned char nKey) const
{
	unsigned int nIndex = nRow;
	unsigned int nWanted = nKey;
	if (nIndex >= nRows)
		return 0.0f;
	const Values_140F841A0& tRow = pRows[nIndex];
	unsigned int nCount = tRow.nCount;
	Value_140F841A0* pValues = tRow.pValues;
	unsigned int i = 0;
	if (!nCount)
		return 0.0f;
	while (pValues[i].nKey != nWanted)
	{
		if (++i >= nCount)
			return 0.0f;
	}
	return pValues[i].fValue;
	return 0.0f;
}
