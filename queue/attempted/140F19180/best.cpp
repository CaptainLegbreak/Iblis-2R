struct Record_140F19180
{
    unsigned int nUnused;                   // 0x00
    unsigned short nOffset;                // 0x04
    unsigned short nPad;                    // 0x06
};

struct Table_140F19180
{
    unsigned int* pData;                    // 0x00
    unsigned int nCount;                    // 0x08

    void Expand(const Record_140F19180* pRows, unsigned short* pOut, unsigned int nRows) const;
};

inline unsigned short GetOffset_140F19180(const Record_140F19180* pRow) { return pRow->nOffset; }

inline void ExpandRow_140F19180(const Table_140F19180* pTable, unsigned short nBase, unsigned int nCount, unsigned short* pOut)
{
    if (nCount)
    {
        unsigned long long nIndex = 0;
        unsigned short* pWrite = pOut;
        unsigned long long nLeft = nCount;
        auto Next = [&] { return static_cast<unsigned short>(nBase + pTable->pData[nIndex++]); };
        do
        {
            *pWrite = Next();
            ++pWrite;
        } while (--nLeft);
    }
}

// Writes the table once a row, each value moved by the row's offset.
// 0x0000000140F19180
void Table_140F19180::Expand(const Record_140F19180* pRows, unsigned short* pOut, unsigned int nRows) const
{
    const Table_140F19180* pTable = this;
    unsigned int nWidth = pTable->nCount;
    unsigned short* pEnd = pOut + static_cast<unsigned int>(nWidth * nRows);
    for (; pOut < pEnd; pOut += nWidth)
    {
        unsigned short nBase = GetOffset_140F19180(pRows);
        ++pRows;
        ExpandRow_140F19180(pTable, nBase, nWidth, pOut);
    }
}

