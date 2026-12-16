struct Keys_14088B300
{
    unsigned int* pData;                        // 0x00
};

struct Table_14088B300
{
    char pad0x00[0x08];
    unsigned int** pBegin;                      // 0x08
    unsigned int** pEnd;                        // 0x10

    bool Has(unsigned int nKey) const
    {
        unsigned long long nRow = (nKey >> 8) & 0xFFF;
        if (nRow >= (unsigned long long)(pEnd - pBegin))
            return false;
        unsigned int* pRow = pBegin[nRow];
        if (!pRow)
            return false;
        return (pRow[nKey & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct Object_14088B300
{
    char pad0x00[0x20];
    Keys_14088B300* pKeys;                      // 0x20
    unsigned long long nKeys;                   // 0x28
    Table_14088B300* apTables[2];               // 0x30

    unsigned int GetTop() const { return pKeys->pData[nKeys - 1]; }
};

// Says whether every one of the two tables has an entry for the key on top of the key stack.
// 0x000000014088B300
bool sub_000000014088B300(Object_14088B300* pObject)
{
    for (Table_14088B300* pTable : pObject->apTables)
    {
        if (!pTable->Has(pObject->GetTop()))
            return false;
    }
    return true;
}
