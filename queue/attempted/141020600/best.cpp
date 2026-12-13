struct Table_141020600
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    unsigned int* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18
};

class Binder_141020600
{
public:
    void Bind(Table_141020600* pTable, void* pFirst, void* pSecond, unsigned int nIndex);

    bool Apply(Table_141020600* pTable, void* pFirst, void* pSecond, unsigned int nValue);   // 0x00000001410288D0
    void Reset();   // 0x0000000141022850
};

// 0x0000000141020600
void Binder_141020600::Bind(Table_141020600* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    if (!pTable || !pTable->pKeys || !pTable->pNames || nIndex >= pTable->nCount)
    {
        Reset();
        return;
    }

    if (!Apply(pTable, pFirst, pSecond, pTable->pValues[nIndex]))
        Reset();
}
