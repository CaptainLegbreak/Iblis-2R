#include <cstring>

inline unsigned long long Length_1401F88B0(const char*);
struct sub_0000000140477D10_Key
{
    // Supported StringView construction boundary over the same16B data/length words; pointer-sized length physicalview labelled non-original.
    sub_0000000140477D10_Key(const char* text){pFirst=(void*)text;pSecond=(void*)Length_1401F88B0(text);}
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
    sub_0000000140477D10_Result Find(const sub_0000000140477D10_Key& tKey);   // 0x0000000140478500
    // iblis: differs non-original read-only lookup key reference view: Win64 both16B by-value and const-reference pass the same R8 pointer; key is local and unused after Find. No callee body or immutable-memory/clobber claim.
};

extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0
// Actual supported93847 StringLength helper shape from completeRunes/CharStats source: zero only in the empty arm, standardstrlen otherwise.
inline unsigned long long Length_1401F88B0(const char* text){unsigned long long n;if(*text)n=strlen(text);else n=0;return n;}

// Looks a name up in one of two tables and returns the entry's value, or 0x1506 when the name is unknown.
// 0x00000001401F88B0
unsigned short sub_00000001401F88B0(const char* szName)
{
    sub_0000000140477D10_Key tKey(szName);
    sub_0000000140477D10_Table* pTable = g_0000000141DEBF76 ? &g_000000014190A3C0 : &g_000000014190A3E0;
    sub_0000000140477D10_Result tResult = pTable->Find(tKey);
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return 0x1506;
}
