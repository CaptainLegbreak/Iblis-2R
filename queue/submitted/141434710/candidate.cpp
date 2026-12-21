// ICU UTrie2 (16-bit) lookup of a code point, then a small per-value table.
extern const unsigned short g_00000001416EC100[];   // 0x00000001416EC100
extern const int g_0000000141704530[];              // 0x0000000141704530

#define TRIE_INDEX_RAW(offset, c) (((int)g_00000001416EC100[(offset) + ((c) >> 5)] << 2) + ((c) & 0x1F))

// 0x0000000141434710
int sub_0000000141434710(int c, int nWhich)
{
    if (nWhich >= 3)
        return 0;
    int nIndex =
        (unsigned int)c < 0xD800 ? TRIE_INDEX_RAW(0, c) :
        (unsigned int)c <= 0xFFFF ? TRIE_INDEX_RAW(c <= 0xDBFF ? 0x140 : 0, c) :
        (unsigned int)c > 0x10FFFF ? 0x136C :
        c >= 0x110000 ? 0x6F78 :
        (((int)g_00000001416EC100[g_00000001416EC100[0x820 + (c >> 11)] + ((c >> 5) & 0x3F)] << 2) + (c & 0x1F));
    return g_0000000141704530[g_00000001416EC100[nIndex] + nWhich];
}
