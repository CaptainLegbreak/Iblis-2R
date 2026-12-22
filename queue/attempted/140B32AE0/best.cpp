extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

// A 20-byte key: 16 bytes and a size.
struct Key_140B32AE0
{
    unsigned char aBytes[16];
    unsigned int nSize;
};

// A short string: bit 0 of the flags set while the text is held inline.
struct SmallString_140B32AE0
{
    unsigned char nFlags;               // 0x00
    char pad01[7];
    union
    {
        char* pHeap;                    // 0x08
        char aInline[8];                // 0x08
    };

    const char* GetText() const
    {
        return (nFlags & 1) ? aInline : pHeap;
    }
};

struct DefaultInfo_140B32AE0
{
    Key_140B32AE0 tFirst;               // 0x00
    Key_140B32AE0 tSecond;              // 0x14
    SmallString_140B32AE0 tName;        // 0x28
};

struct Defaults_140B32AE0
{
    char pad000[0x1A8];
    DefaultInfo_140B32AE0 tDefault;     // 0x1A8
};

struct Info_140B32AE0
{
    Key_140B32AE0 tFirst;               // 0x00
    Key_140B32AE0 tSecond;              // 0x14
    const char* szName;                 // 0x28
    unsigned char nKind;                // 0x30
    bool bFlag;                         // 0x31
    void* pExtra;                       // 0x38
};

struct Shared_140B32AE0
{
    virtual void Slot0();
    virtual void Release();             // 0x08
    long volatile nRefs;                // 0x08
};

struct SharedRef_140B32AE0
{
    Shared_140B32AE0* pObject;

    SharedRef_140B32AE0() : pObject(nullptr) {}
    ~SharedRef_140B32AE0()
    {
        if (pObject && _InterlockedDecrement(&pObject->nRefs) == 0)
            pObject->Release();
    }
};

struct Resolver_140B32AE0;
bool sub_0000000140B33730(Resolver_140B32AE0* pThis, const char* szPath, Info_140B32AE0* pInfo);   // 0x0000000140B33730
bool sub_0000000140B32F10(Resolver_140B32AE0* pThis, const char* szPath, Info_140B32AE0* pInfo, SharedRef_140B32AE0&& tOut);   // 0x0000000140B32F10

// strncmp as written inline: stops at the end of the text or the first difference.
inline int CompareN_140B32AE0(const char* szText, const char* szPattern, unsigned long long nLength)
{
    while (nLength--)
    {
        int c1 = (unsigned char)*szText++;
        int c2 = (unsigned char)*szPattern++;
        if (!c1 || c1 != c2)
            return c1 - c2;
    }
    return 0;
}

struct Resolver_140B32AE0
{
    Defaults_140B32AE0* pDefaults;      // 0x00

    bool sub_0000000140B32AE0(const char* szPath, Info_140B32AE0* pInfo);
};

// Resolves a path: ".tact:" paths by key, other paths by lookup; with no path, fills in the defaults.
// 0x0000000140B32AE0
bool Resolver_140B32AE0::sub_0000000140B32AE0(const char* szPath, Info_140B32AE0* pInfo)
{
    if (szPath && *szPath)
    {
        if (!CompareN_140B32AE0(szPath, ".tact:", 6))
            return sub_0000000140B33730(this, szPath + 6, pInfo);
        return sub_0000000140B32F10(this, szPath, pInfo, SharedRef_140B32AE0());
    }
    const DefaultInfo_140B32AE0& tDefault = this->pDefaults->tDefault;
    pInfo->tFirst = tDefault.tFirst;
    pInfo->tSecond = tDefault.tSecond;
    pInfo->nKind = 0x10;
    pInfo->szName = tDefault.tName.GetText();
    pInfo->bFlag = false;
    pInfo->pExtra = nullptr;
    return false;
}
