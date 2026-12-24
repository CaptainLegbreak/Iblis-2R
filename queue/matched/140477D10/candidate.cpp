struct sub_0000000140477D10_Key
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_0000000140477D10_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_0000000140477D10_Result
{
    sub_0000000140477D10_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_0000000140477D10_Table
{
    char aUnk00[0x20];
    sub_0000000140477D10_Result Find(sub_0000000140477D10_Key tKey);   // 0x0000000140478500
};

extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0
extern unsigned short g_000000014189F6E4;   // 0x000000014189F6E4

// Looks the key up in one of two tables and returns the entry's value, or the default.
// 0x0000000140477D10
unsigned short sub_0000000140477D10(sub_0000000140477D10_Key* pKey)
{
    sub_0000000140477D10_Table* pTable = g_0000000141DEBF76 ? &g_000000014190A3C0 : &g_000000014190A3E0;
    sub_0000000140477D10_Result tResult = pTable->Find({ pKey->pFirst, pKey->pSecond });
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return g_000000014189F6E4;
}
