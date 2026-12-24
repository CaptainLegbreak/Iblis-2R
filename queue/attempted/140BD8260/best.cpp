int sub_0000000140B4BC80(const char* pLeft, const char* pRight, unsigned long long nSize);   // 0x0000000140B4BC80

struct Text_140BD8260
{
    const char* pData;           // 0x00
    unsigned long long nSize;    // 0x08
};

struct Entry_140BD8260
{
    char pad0[0x10];
    const char* pName;           // 0x10
    char pad18[0x60 - 0x18];
    bool bNamed;                 // 0x60
    char pad61[0xC0 - 0x61];
    unsigned long long nNameSize;   // 0xC0
    char padC8[0x220 - 0xC8];
    bool bUsed;                  // 0x220
    char pad221[0x228 - 0x221];
};

struct Table_140BD8260
{
    char pad0[0x18];
    Entry_140BD8260* pEntries;   // 0x18
};

struct Owner_140BD8260
{
    char pad0[8];
    Table_140BD8260* pTable;     // 0x08
};

// Orders the text against the name of an entry in use: 0 when the text sorts first (or the entry has no name),
// 1 when they are the same, 2 when the text sorts after. Shorter text sorts first.
// 0x0000000140BD8260
int sub_0000000140BD8260(Owner_140BD8260* pOwner, Text_140BD8260* pText, unsigned long long* pIndex)
{
    int nResult = 0;
    Entry_140BD8260* pEntries = pOwner->pTable->pEntries;
    unsigned long long nIndex = *pIndex;
    Text_140BD8260 tText = *pText;
    if (pEntries[nIndex].bUsed && pEntries[nIndex].bNamed)
    {
        int nOrder = static_cast<int>(tText.nSize) - static_cast<int>(pEntries[nIndex].nNameSize);
        if (nOrder == 0)
            nOrder = sub_0000000140B4BC80(tText.pData, pEntries[nIndex].pName, pEntries[nIndex].nNameSize);
        if (nOrder >= 0)
            nResult = (nOrder != 0) + 1;
    }
    return nResult;
}
