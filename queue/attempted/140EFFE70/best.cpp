struct Value_140EFFE70
{
	unsigned int nKey;   // +0x00
	float fValue;        // +0x04
};

struct Values_140EFFE70
{
	Value_140EFFE70* pValues;   // +0x00
	unsigned int nCount;        // +0x08
};

struct Table_140EFFE70
{
	char pad00[0x50];
	Values_140EFFE70* pRows;   // +0x50
	unsigned int nRows;        // +0x58

	float GetValue(unsigned char nRow, unsigned char nKey) const;
};

// 0x0000000140EFFE70
float Table_140EFFE70::GetValue(unsigned char nRow, unsigned char nKey) const
{
	unsigned int nIndex = nRow;
	unsigned int nWanted = nKey;
	if (nIndex >= nRows)
		return 0.0f;
	const Values_140EFFE70& tRow = pRows[nIndex];
	unsigned int nCount = tRow.nCount;
	Value_140EFFE70* pValues = tRow.pValues;
	unsigned int i = 0;
	if (!nCount)
		return 0.0f;
	{  do { {
		if (++i >= nCount)
			return 0.0f;
	}  } while (pValues[i].nKey != nWanted); }
	return pValues[i].fValue;
	return 0.0f;
}
