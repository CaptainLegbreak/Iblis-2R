struct sub_00000001404C3BF0_Key
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_00000001404C3BF0_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_00000001404C3BF0_Result
{
    sub_00000001404C3BF0_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_00000001404C3BF0_Table
{
    char aUnk00[0x20];
    sub_00000001404C3BF0_Result Find(sub_00000001404C3BF0_Key tKey);   // 0x00000001404C4480
};

extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0;   // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0;   // 0x00000001419F95D0
extern unsigned short g_000000014198E774;   // 0x000000014198E774

// Looks the key up in one of two tables and returns the entry's value, or the default.
// 0x00000001404C3BF0
unsigned short sub_00000001404C3BF0(sub_00000001404C3BF0_Key* pKey)
{
    sub_00000001404C3BF0_Table* pTable = g_0000000141EDB11E ? &g_00000001419F95B0 : &g_00000001419F95D0;
    sub_00000001404C3BF0_Result tResult = pTable->Find({ pKey->pFirst, pKey->pSecond });
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return g_000000014198E774;
}
