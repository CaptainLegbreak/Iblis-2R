struct Table_14101E390
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned int* pValues;                  // 0x10
    unsigned int nValues;                   // 0x18
};

struct Object_14101E390;

bool sub_00000001410247D0(Object_14101E390* pThis, Table_14101E390* pTable, void* pArg3, void* pArg4, bool bFlag, unsigned int nValue, void* pArg7); // 0x00000001410247D0
void sub_0000000141024780(Object_14101E390* pThis); // 0x0000000141024780

// 0x000000014101E390
void sub_000000014101E390(Object_14101E390* pThis, Table_14101E390* pTable, void* pArg3, void* pArg4, unsigned int nIndex, void* pArg6)
{
    if (pTable && pTable->p00 && pTable->p08 && nIndex < pTable->nValues)
    {
        unsigned int nValue = pTable->pValues[nIndex];
        if (sub_00000001410247D0(pThis, pTable, pArg3, pArg4, false, nValue, pArg6))
            return;
    }
    sub_0000000141024780(pThis);
}
