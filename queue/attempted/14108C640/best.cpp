// 0x000000014108C640  gathers 32-bit values from a table through an index array: out[i] = table[indices[i]].

struct Table_14108C640
{
    const unsigned int* pData;      // 0x00
};

// 0x000000014108C640
void sub_000000014108C640(unsigned int* pOut, const Table_14108C640* pTable, const unsigned int* pIndices, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
        pOut[i] = pTable->pData[pIndices[i]];
}
