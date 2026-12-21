extern const unsigned short g_00000001416FA0B0[];   // 0x00000001416FA0B0

#define TRIE_INDEX_RAW(offset, c) ((((int)g_00000001416FA0B0[(offset) + ((c) >> 5)]) << 2) + ((c) & 0x1f))

// ICU-style u_isgraph: looks the code point up in the 16-bit properties trie and returns true unless its general
// category is Cn, Zs, Zl, Zp, Cc or Cs (mask 0x4F001).
// 0x0000000141434360
bool sub_0000000141434360(int c)
{
    int nIndex;
    if ((unsigned int)c < 0xd800)
        nIndex = TRIE_INDEX_RAW(0, c);
    else if ((unsigned int)c <= 0xffff)
        nIndex = TRIE_INDEX_RAW(c <= 0xdbff ? 0x140 : 0, c);
    else if ((unsigned int)c > 0x10ffff)
        nIndex = 0x11b8;
    else if (c >= 0x110000)
        nIndex = 0x5128;
    else
        nIndex = (((int)g_00000001416FA0B0[g_00000001416FA0B0[0x820 + (c >> 11)] + ((c >> 5) & 0x3f)]) << 2) + (c & 0x1f);
    unsigned short nProps = g_00000001416FA0B0[nIndex];
    return ((1u << (nProps & 0x1f)) & 0x4f001) == 0;
}
