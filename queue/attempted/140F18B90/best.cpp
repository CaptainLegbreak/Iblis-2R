struct Record_140F18B90
{
    unsigned int nUnused;                   // 0x00
    unsigned int nOffset;                // 0x04
};

struct Table_140F18B90
{
    unsigned int* pData;                    // 0x00
    unsigned int nCount;                    // 0x08

    void Expand(const Record_140F18B90* pRows, unsigned int* pOut, unsigned int nRows) const;
};

inline unsigned int GetOffset_140F18B90(const Record_140F18B90* pRow) { return pRow->nOffset; }

inline void ExpandRow_140F18B90(const Table_140F18B90* pTable, unsigned int nBase, unsigned int nCount, unsigned int* pOut)
{
    if (nCount)
    {
        unsigned long long nIndex = 0;
        unsigned int* pWrite = pOut;
        unsigned long long nLeft = nCount;
        auto Next = [&] { return static_cast<unsigned int>(nBase + pTable->pData[nIndex++]); };
        do
        {
            *pWrite = Next();
            ++pWrite;
        } while (--nLeft);
    }
}

// Writes the table once a row, each value moved by the row's offset.
// 0x0000000140F18B90
void Table_140F18B90::Expand(const Record_140F18B90* pRows, unsigned int* pOut, unsigned int nRows) const
{
    const Table_140F18B90* pTable = this;
    unsigned int nWidth = pTable->nCount;
    unsigned int* pEnd = pOut + static_cast<unsigned int>(nWidth * nRows);
    for (; pOut < pEnd; pOut += nWidth)
    {
        unsigned int nBase = GetOffset_140F18B90(pRows);
        ++pRows;
        ExpandRow_140F18B90(pTable, nBase, nWidth, pOut);
    }
}

