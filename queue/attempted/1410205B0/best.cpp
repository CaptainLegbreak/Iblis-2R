struct Table_1410205B0
{
    void* pKeys;                            // 0x00
    void* pNames;                           // 0x08
    unsigned int* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18
};

class Binder_1410205B0
{
public:
    void Bind(Table_1410205B0* pTable, void* pFirst, void* pSecond, unsigned int nIndex);

    bool Apply(Table_1410205B0* pTable, void* pFirst, void* pSecond, unsigned int nValue);   // 0x0000000141028730
    void Reset();   // 0x0000000141024780
};

// 0x00000001410205B0
void Binder_1410205B0::Bind(Table_1410205B0* pTable, void* pFirst, void* pSecond, unsigned int nIndex)
{
    if (!pTable || !pTable->pKeys || !pTable->pNames || nIndex >= pTable->nCount)
    {
        Reset();
        return;
    }

    if (!Apply(pTable, pFirst, pSecond, pTable->pValues[nIndex]))
        Reset();
}
