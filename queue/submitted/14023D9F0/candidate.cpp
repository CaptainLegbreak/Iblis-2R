inline unsigned long long Length_14023D9F0(const char*);
struct sub_00000001404C3BF0_Key
{
    // Supported StringView construction boundary over the same16B data/length words; pointer-sized length physicalview labelled non-original.
    sub_00000001404C3BF0_Key(const char* text){pFirst=(void*)text;pSecond=(void*)Length_14023D9F0(text);}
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
    sub_00000001404C3BF0_Result Find(const sub_00000001404C3BF0_Key& tKey);   // 0x00000001404C4480
    // iblis: differs non-original read-only lookup key reference view: Win64 both16B by-value and const-reference pass the same R8 pointer; key is local and unused after Find. No callee body or immutable-memory/clobber claim.
};

extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0;   // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0;   // 0x00000001419F95D0
extern "C" unsigned long long strlen(const char*);
// Actual supported93847 StringLength helper shape from completeRunes/CharStats source: zero only in the empty arm, standardstrlen otherwise.
inline unsigned long long Length_14023D9F0(const char* text){unsigned long long n;if(*text)n=strlen(text);else n=0;return n;}

// Looks a name up in one of two tables and returns the entry's value, or 0x1506 when the name is unknown.
// 0x000000014023D9F0
unsigned short sub_000000014023D9F0(const char* szName)
{
    sub_00000001404C3BF0_Key tKey(szName);
    sub_00000001404C3BF0_Table* pTable = g_0000000141EDB11E ? &g_00000001419F95B0 : &g_00000001419F95D0;
    sub_00000001404C3BF0_Result tResult = pTable->Find(tKey);
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return 0x1506;
}
