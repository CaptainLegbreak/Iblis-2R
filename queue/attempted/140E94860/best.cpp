struct Record_140E94860
{
    unsigned int nUnused;                   // 0x00
    unsigned int nOffset;                // 0x04
};

struct Table_140E94860
{
    unsigned int* pData;                    // 0x00
    unsigned int nCount;                    // 0x08

    void Expand(const Record_140E94860* pRows, unsigned int* pOut, unsigned int nRows) const;
};

inline unsigned int GetOffset_140E94860(const Record_140E94860* pRow) { return pRow->nOffset; }

inline void ExpandRow_140E94860(const Table_140E94860* pTable, unsigned int nBase, unsigned int nCount, unsigned int* pOut)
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
// 0x0000000140E94860
void Table_140E94860::Expand(const Record_140E94860* pRows, unsigned int* pOut, unsigned int nRows) const
{
    const Table_140E94860* pTable = this;
    unsigned int nWidth = pTable->nCount;
    unsigned int* pEnd = pOut + static_cast<unsigned int>(nWidth * nRows);
    for (; pOut < pEnd; pOut += nWidth)
    {
        unsigned int nBase = GetOffset_140E94860(pRows);
        ++pRows;
        ExpandRow_140E94860(pTable, nBase, nWidth, pOut);
    }
}

