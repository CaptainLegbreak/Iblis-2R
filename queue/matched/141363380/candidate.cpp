// Packs a short tag string into an integer, first character highest.
static inline unsigned int MakeTag_141363380(const char* szTag)
{
    unsigned int nTag = 0;
    for (; *szTag; ++szTag)
        nTag = (nTag << 8) | (unsigned char)*szTag;
    return nTag;
}

// The platform tag: "STEA" when asked for the store tag, otherwise the cached "Wn64".
// 0x0000000141363380
unsigned int sub_0000000141363380(void* pUnused, bool bStore)
{
    if (bStore)
        return MakeTag_141363380("STEA");
    static const unsigned int s_nPlatform = MakeTag_141363380("Wn64");
    return s_nPlatform;
}
