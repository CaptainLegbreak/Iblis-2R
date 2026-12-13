struct Table_141021190
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    unsigned int* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18
};

class Binder_141021190
{
public:
    void Bind(Table_141021190* pTable, void* pFirst, void* pSecond, unsigned int nIndex);

    bool Apply(Table_141021190* pTable, void* pFirst, void* pSecond, unsigned int nValue);   // 0x0000000141028A70
    void Reset();   // 0x0000000141024780
};

// 0x0000000141021190
void Binder_141021190::Bind(Table_141021190* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    if (!pTable || !pTable->pKeys || !pTable->pNames || nIndex >= pTable->nCount)
    {
        Reset();
        return;
    }

    if (!Apply(pTable, pFirst, pSecond, pTable->pValues[nIndex]))
        Reset();
}
