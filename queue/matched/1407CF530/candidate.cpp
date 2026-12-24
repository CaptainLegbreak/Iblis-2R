// Loads everything a model's "dependencies" list names: textures, skeletons and the rest, once per file.
struct Object_1407CDF10
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
};
void sub_00000001407CFAC0(int nHash);   // 0x00000001407CFAC0

struct ObjectRef_1407CDF10
{
    Object_1407CDF10* p;

    __forceinline ~ObjectRef_1407CDF10()
    {
        if (p)
            sub_00000001407CFAC0(p->nHash);
    }
};
struct Acquired_1407CDF10
{
    ObjectRef_1407CDF10 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
__declspec(noalias) Acquired_1407CDF10 sub_00000001407CF3C0(const char* pName);   // 0x00000001407CF3C0

struct JsonRef_1407CF530
{
    void* pValue;                           // 0x00
};
struct ModelList_1407CF810
{
    void* p;                                // 0x00
    bool bDone;                             // 0x08
};
struct Models_1407D48E0;
struct Loader_1407D48E0
{
    Models_1407D48E0* pModels;              // 0x00
    bool bDecalsOnly;                       // 0x08
};
struct JsonRef_1407D32F0;
struct JsonRef_1407D3630;
struct Models_1407D3630;
struct JsonRef_1407D3990;
struct Models_1407D3990;
struct JsonRef_1407D3CF0;
struct Models_1407D3CF0;
struct JsonRef_1407D4050;
struct Models_1407D4050;
struct JsonRef_1407D4590;
struct Models_1407D4590;
struct JsonRef_1407D48E0;
struct JsonRef_1407D4CC0;
struct Models_1407D4CC0;
struct JsonRef_1407D5080;
struct Models_1407D5080;

// Each loads the files that its own list in the model's data names. None of them reads its second argument.
void sub_00000001407D32F0(const char* szPath, void* pUnused, const JsonRef_1407D32F0& tJson, ModelList_1407CF810* pModels);   // 0x00000001407D32F0
void sub_00000001407D3630(const char* szPath, void* pUnused, const JsonRef_1407D3630& tJson, Models_1407D3630** ppModels);   // 0x00000001407D3630
void sub_00000001407D3990(const char* szPath, void* pUnused, const JsonRef_1407D3990& tJson, Models_1407D3990** ppModels);   // 0x00000001407D3990
void sub_00000001407D3CF0(const char* szPath, void* pUnused, const JsonRef_1407D3CF0& tJson, Models_1407D3CF0** ppModels);   // 0x00000001407D3CF0
void sub_00000001407D4050(const char* szPath, void* pUnused, const JsonRef_1407D4050& tJson, Models_1407D4050** ppModels);   // 0x00000001407D4050
void sub_00000001407D4590(const char* szPath, void* pUnused, const JsonRef_1407D4590& tJson, Models_1407D4590** ppModels);   // 0x00000001407D4590
void sub_00000001407D48E0(const char* szPath, void* pUnused, const JsonRef_1407D48E0& tJson, Loader_1407D48E0* pLoader);   // 0x00000001407D48E0
void sub_00000001407D4CC0(const char* szPath, void* pUnused, const JsonRef_1407D4CC0& tJson, Models_1407D4CC0** ppModels);   // 0x00000001407D4CC0
void sub_00000001407D5080(const char* szPath, void* pUnused, const JsonRef_1407D5080& tJson, Models_1407D5080** ppModels);   // 0x00000001407D5080

// Compares the first characters of two texts.
__forceinline int CompareText(const char* szFirst, const char* szSecond, unsigned long long nLength)
{
    while (nLength--)
    {
        const int nFirst = static_cast<unsigned char>(*szFirst++);
        const int nSecond = static_cast<unsigned char>(*szSecond++);
        if (!nFirst || nFirst != nSecond)
            return nFirst - nSecond;
    }
    return 0;
}

// The place where the text holds the part, or null.
__forceinline const char* FindText(const char* szText, const char* szPart, unsigned long long nLength)
{
    for (const char* p = szText; *p; ++p)
    {
        if (CompareText(p, szPart, nLength) == 0)
            return p;
    }
    return nullptr;
}

// The number of characters before the end of the text.
__forceinline unsigned long long CountText(const char* szText)
{
    unsigned long long nLength = 0;
    while (szText[nLength])
        ++nLength;
    return nLength;
}

// The value of every second argument below isn't known: the callees don't read it and the original no longer sets it.
// 0x00000001407CF530
void sub_00000001407CF530(const char* szPath, const JsonRef_1407CF530& tJson)
{
    const Acquired_1407CDF10 tAcquired = sub_00000001407CF3C0(szPath);
    void* pModels = tAcquired.tObject.p->aData;
    if (tAcquired.bKnown)
        return;
    // Steering, inferred, no code: the count goes unused and leaves nothing. With it, the compiler numbers the last
    // of the four searches below as the original does.
    CountText(".json");
    const bool bPreset = FindText(szPath, "data/hd/env/preset/", 19) && !FindText(szPath, "data/hd/env/preset/ui/", 22);
    const bool bPlayer = FindText(szPath, "data/hd/character/player/", 25) && FindText(szPath, ".json", 5);
    if (!bPreset)
    {
        ModelList_1407CF810 tList = { pModels, bPlayer };
        sub_00000001407D32F0(szPath, nullptr, reinterpret_cast<const JsonRef_1407D32F0&>(tJson), &tList);
    }
    {
        Models_1407D3630* p = static_cast<Models_1407D3630*>(pModels);
        sub_00000001407D3630(szPath, nullptr, reinterpret_cast<const JsonRef_1407D3630&>(tJson), &p);
    }
    {
        Models_1407D3990* p = static_cast<Models_1407D3990*>(pModels);
        sub_00000001407D3990(szPath, nullptr, reinterpret_cast<const JsonRef_1407D3990&>(tJson), &p);
    }
    {
        Models_1407D3CF0* p = static_cast<Models_1407D3CF0*>(pModels);
        sub_00000001407D3CF0(szPath, nullptr, reinterpret_cast<const JsonRef_1407D3CF0&>(tJson), &p);
    }
    {
        Models_1407D4050* p = static_cast<Models_1407D4050*>(pModels);
        sub_00000001407D4050(szPath, nullptr, reinterpret_cast<const JsonRef_1407D4050&>(tJson), &p);
    }
    {
        Models_1407D4590* p = static_cast<Models_1407D4590*>(pModels);
        sub_00000001407D4590(szPath, nullptr, reinterpret_cast<const JsonRef_1407D4590&>(tJson), &p);
    }
    {
        Loader_1407D48E0 tLoader = { static_cast<Models_1407D48E0*>(pModels), bPreset };
        sub_00000001407D48E0(szPath, nullptr, reinterpret_cast<const JsonRef_1407D48E0&>(tJson), &tLoader);
    }
    {
        Models_1407D4CC0* p = static_cast<Models_1407D4CC0*>(pModels);
        sub_00000001407D4CC0(szPath, nullptr, reinterpret_cast<const JsonRef_1407D4CC0&>(tJson), &p);
    }
    {
        Models_1407D5080* p = static_cast<Models_1407D5080*>(pModels);
        sub_00000001407D5080(szPath, nullptr, reinterpret_cast<const JsonRef_1407D5080&>(tJson), &p);
    }
}
