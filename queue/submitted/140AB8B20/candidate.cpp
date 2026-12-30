#include <atomic>

// A 20-byte key: 16 bytes and a size.
struct Key_140AB8B20
{
    unsigned char aBytes[16];
    unsigned int nSize;
};

// A short string: bit 0 of the flags set while the text is held inline.
struct SmallString_140AB8B20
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

struct DefaultInfo_140AB8B20
{
    Key_140AB8B20 tFirst;               // 0x00
    Key_140AB8B20 tSecond;              // 0x14
    SmallString_140AB8B20 tName;        // 0x28
};

struct Defaults_140AB8B20
{
    char pad000[0x1A8];
    DefaultInfo_140AB8B20 tDefault;     // 0x1A8
};

struct Info_140AB8B20
{
    Key_140AB8B20 tFirst;               // 0x00
    Key_140AB8B20 tSecond;              // 0x14
    const char* szName;                 // 0x28
    unsigned char nKind;                // 0x30
    bool bFlag;                         // 0x31
    void* pExtra;                       // 0x38
};

struct Shared_140AB8B20
{
    virtual void Slot0();
    virtual void Release();             // 0x08
    std::atomic<int> nRefs;             // 0x08
};

struct SharedRef_140AB8B20
{
    Shared_140AB8B20* pObject;

    SharedRef_140AB8B20() : pObject(nullptr) {}
    ~SharedRef_140AB8B20()
    {
        if (pObject && pObject->nRefs.fetch_sub(1) - 1 == 0)
            pObject->Release();
    }
};

struct Resolver_140AB8B20;
bool sub_0000000140AB9770(Resolver_140AB8B20* pThis, const char* szPath, Info_140AB8B20* pInfo);   // 0x0000000140AB9770
// iblis: differs this unit's own types for the same values
// LTCG dropped the last argument. In the Debug build (0x143563520) it is a flag, the last parameter of the function
// below handed on.
bool sub_0000000140AB8F50(Resolver_140AB8B20* pThis, const char* szPath, Info_140AB8B20* pInfo, SharedRef_140AB8B20&& tOut, bool bLast);   // 0x0000000140AB8F50

// strncmp as written inline: stops at the end of the text or the first difference.
inline int CompareN_140AB8B20(const char* szText, const char* szPattern, unsigned long long nLength)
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

struct Resolver_140AB8B20
{
    Defaults_140AB8B20* pDefaults;      // 0x00

    bool sub_0000000140AB8B20(const char* szPath, Info_140AB8B20* pInfo, bool bLast);
};

// Resolves a path: ".tact:" paths by key, other paths by lookup; with no path, fills in the defaults.
// 0x0000000140AB8B20
bool Resolver_140AB8B20::sub_0000000140AB8B20(const char* szPath, Info_140AB8B20* pInfo, bool bLast)
{
    if (szPath && *szPath)
    {
        if (!CompareN_140AB8B20(szPath, ".tact:", 6))
            return sub_0000000140AB9770(this, szPath + 6, pInfo);
        return sub_0000000140AB8F50(this, szPath, pInfo, SharedRef_140AB8B20(), bLast);
    }
    const DefaultInfo_140AB8B20& tDefault = this->pDefaults->tDefault;
    pInfo->tFirst = tDefault.tFirst;
    pInfo->tSecond = tDefault.tSecond;
    pInfo->nKind = 0x10;
    pInfo->szName = tDefault.tName.GetText();
    pInfo->bFlag = false;
    pInfo->pExtra = nullptr;
    return false;
}
