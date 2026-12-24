// Looks up one of a build config's manifest entries by name ("download_manifest", "install_manifest" or
// "size_manifest") and fills a view of it: its two hashes and a pointer to its text. Returns 6 for any other name.
static inline bool Equal_140AB9770(const char* pLeft, const char* pRight)
{
    int nLeft = (unsigned char)*pLeft++;
    int nRight = (unsigned char)*pRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*pLeft++;
        nRight = (unsigned char)*pRight++;
    }
    return nLeft == nRight;
}

struct Hash_140AB9770
{
    unsigned char aBytes[16];
    unsigned int nSize;
};

struct Manifest_140AB9770
{
    Hash_140AB9770 tContent;                // 0x00
    Hash_140AB9770 tEncoded;                // 0x14
    unsigned char bInline;                  // 0x28  bit 0: the text is in aText
    char pad29[0x07];
    union
    {
        const char* pText;                  // 0x30
        char aText[0x18];
    };
};

struct Config_140AB9770
{
    char pad00[0x88];
    Manifest_140AB9770 tDownload;           // 0x88
    Manifest_140AB9770 tInstall;            // 0xD0
    Manifest_140AB9770 tSize;               // 0x118
};

struct View_140AB9770
{
    Hash_140AB9770 tContent;                // 0x00
    Hash_140AB9770 tEncoded;                // 0x14
    const char* pText;                      // 0x28
    unsigned char nKind;                    // 0x30
    unsigned char bOwned;                   // 0x31
    char pad32[0x06];
    unsigned long long nLength;             // 0x38
};


static inline unsigned char Fill_140AB9770(View_140AB9770* pView, const Manifest_140AB9770& tManifest)
{
    pView->tContent = tManifest.tContent;
    pView->tEncoded = tManifest.tEncoded;
    pView->nKind = 0x10;
    pView->pText = (tManifest.bInline & 1) ? tManifest.aText : tManifest.pText;
    pView->bOwned = 0;
    pView->nLength = 0;
    return 0;
}

// 0x0000000140AB9770
unsigned char sub_0000000140AB9770(Config_140AB9770* const& pConfig, const char* pName, View_140AB9770* pView)
{
    if (Equal_140AB9770(pName, "download_manifest"))
        return Fill_140AB9770(pView, pConfig->tDownload);
    if (Equal_140AB9770(pName, "install_manifest"))
        return Fill_140AB9770(pView, pConfig->tInstall);
    if (Equal_140AB9770(pName, "size_manifest"))
        return Fill_140AB9770(pView, pConfig->tSize);
    return 6;
}
