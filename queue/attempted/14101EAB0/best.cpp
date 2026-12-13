struct Buf1410230B0
{
    void* pData;           // +0x00
    unsigned int nStride;  // +0x08
    unsigned int nCount;   // +0x0C
};

struct sub_000000014101EAB0_Table
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    unsigned int* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

bool sub_0000000141027AB0(Buf1410230B0* pBuf, sub_000000014101EAB0_Table* pTable, void* a3, void* a4, void* a5, void* a6, void* a7, unsigned int nId);   // 0x0000000141027AB0
void sub_00000001410230B0(Buf1410230B0* pBuf);   // 0x00000001410230B0

// 0x000000014101EAB0
void sub_000000014101EAB0(Buf1410230B0* pBuf, sub_000000014101EAB0_Table* pTable, void* a3, void* a4, void* a5, unsigned int nIndex)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nCount)
    {
        void* a6;
        void* a7;
        if (sub_0000000141027AB0(pBuf, pTable, a3, a4, a5, a6, a7, pTable->pIds[nIndex]))
            return;
    }
    sub_00000001410230B0(pBuf);
}
