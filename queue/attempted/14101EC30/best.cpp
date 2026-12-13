struct Buf1410230B0
{
    void* pData;           // +0x00
    unsigned int nStride;  // +0x08
    unsigned int nCount;   // +0x0C
};

struct sub_000000014101EC30_Table
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    unsigned int* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

bool sub_0000000141028210(Buf1410230B0* pBuf, sub_000000014101EC30_Table* pTable, void* a3, void* a4, void* a5, void* a6, void* a7, unsigned int nId);   // 0x0000000141028210
void sub_0000000141024310(void* pThis);   // 0x0000000141024310

// 0x000000014101EC30
void sub_000000014101EC30(Buf1410230B0* pBuf, sub_000000014101EC30_Table* pTable, void* a3, void* a4, void* a5, unsigned int nIndex)
{
    if (pTable && pTable->pFirst && pTable->pSecond && nIndex < pTable->nCount)
    {
        void* a6;
        void* a7;
        if (sub_0000000141028210(pBuf, pTable, a3, a4, a5, a6, a7, pTable->pIds[nIndex]))
            return;
    }
    sub_0000000141024310(pBuf);
}
