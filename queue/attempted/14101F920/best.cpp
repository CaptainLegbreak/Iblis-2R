struct Table_14101F920
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    unsigned int* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18
};

class Binder_14101F920
{
public:
    void Bind(Table_14101F920* pTable, void* pFirst, void* pSecond, unsigned int nIndex);

    bool Apply(Table_14101F920* pTable, void* pFirst, void* pSecond, unsigned int nValue);   // 0x0000000141028590
    void Reset();   // 0x0000000141024780
};

// 0x000000014101F920
void Binder_14101F920::Bind(Table_14101F920* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    if (!pTable || !pTable->pKeys || !pTable->pNames || nIndex >= pTable->nCount)
    {
        Reset();
        return;
    }

    if (!Apply(pTable, pFirst, pSecond, pTable->pValues[nIndex]))
        Reset();
}
