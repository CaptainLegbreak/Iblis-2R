// Returns true when the id on top of the stack is missing from either of the two paged id tables.
struct Table_14088B3A0
{
    void* p00;                                  // 0x00
    unsigned int** ppBegin;                     // 0x08
    unsigned int** ppEnd;                       // 0x10

    bool Contains(unsigned int nId) const
    {
        unsigned long long nPage = (nId >> 8) & 0xFFF;
        if (nPage >= (unsigned long long)(ppEnd - ppBegin))
            return false;
        unsigned int* pPage = ppBegin[nPage];
        if (!pPage)
            return false;
        return (pPage[nId & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct Storage_14088B3A0
{
    unsigned int* pData;                        // 0x00
};

struct Owner_14088B3A0
{
    char aUnk00[0x20];
    Storage_14088B3A0* pStack;                  // 0x20
    unsigned long long nStack;                  // 0x28
    Table_14088B3A0* apTables[2];               // 0x30
};

// 0x000000014088B3A0
bool sub_000000014088B3A0(Owner_14088B3A0* pThis)
{
    unsigned int nId = pThis->pStack->pData[pThis->nStack - 1];
    Table_14088B3A0** ppLast = pThis->apTables + 1;
    for (Table_14088B3A0** ppTable = pThis->apTables; ppTable != ppLast; ++ppTable)
    {
        if (!(*ppTable)->Contains(nId))
            return true;
    }
    return !(*ppLast)->Contains(nId);
}
