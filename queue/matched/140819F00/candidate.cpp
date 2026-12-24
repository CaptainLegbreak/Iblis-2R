struct Keys_140819F00
{
    unsigned int* pData;                        // 0x00
};

struct Table_140819F00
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

struct Object_140819F00
{
    char pad0x00[0x20];
    Keys_140819F00* pKeys;                      // 0x20
    unsigned long long nKeys;                   // 0x28
    Table_140819F00* apTables[2];               // 0x30

    unsigned int GetTop() const { return pKeys->pData[nKeys - 1]; }
};

// Says whether every one of the two tables has an entry for the key on top of the key stack.
// 0x0000000140819F00
bool sub_0000000140819F00(Object_140819F00* pObject)
{
    for (Table_140819F00* pTable : pObject->apTables)
    {
        if (!pTable->Has(pObject->GetTop()))
            return false;
    }
    return true;
}
