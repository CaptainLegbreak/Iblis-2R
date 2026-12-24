// 0x0000000141008370  gathers 32-bit values from a table through an index array: out[i] = table[indices[i]].

struct Table_141008370
{
    const unsigned int* pData;      // 0x00
};

// 0x0000000141008370
void sub_0000000141008370(unsigned int* pOut, const Table_141008370* pTable, const unsigned int* pIndices, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
        pOut[i] = pTable->pData[pIndices[i]];
}
