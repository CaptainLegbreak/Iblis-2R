struct Index_140F8F380
{
    int n;
};
extern Index_140F8F380 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int

struct Scale_140F8F380
{
    float fScale;                 // 0x00
    float fOffset;                // 0x04
    int n08;                      // 0x08
    Index_140F8F380 tIndex;       // 0x0C
    int nCount;                   // 0x10
    int n14;                      // 0x14

    Scale_140F8F380();
};

// The defaults: scale one, no offset, no index, a count of one.
// 0x0000000140F8F380
Scale_140F8F380::Scale_140F8F380()
    : fScale(1.0f), fOffset(0.0f), n08(0), tIndex(g_0000000141C48F60), nCount(1), n14(0)
{
}
