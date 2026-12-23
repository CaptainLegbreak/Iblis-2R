// Loads everything a model's "dependencies" list names: textures, skeletons and the rest, once per file.
struct Object_14083F070
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
};
void sub_0000000140840C20(int nHash);   // 0x0000000140840C20

struct ObjectRef_14083F070
{
    Object_14083F070* p;

    __forceinline ~ObjectRef_14083F070()
    {
        if (p)
            sub_0000000140840C20(p->nHash);
    }
};
struct Acquired_14083F070
{
    ObjectRef_14083F070 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
__declspec(noalias) Acquired_14083F070 sub_0000000140840520(const char* pName);   // 0x0000000140840520

struct JsonRef_140840690
{
    void* pValue;                           // 0x00
};
struct ModelList_140840970
{
    void* p;                                // 0x00
    bool bDone;                             // 0x08
};
struct Models_140845A50;
struct Loader_140845A50
{
    Models_140845A50* pModels;              // 0x00
    bool bDecalsOnly;                       // 0x08
};
struct JsonRef_140844460;
struct JsonRef_1408447A0;
struct Models_1408447A0;
struct JsonRef_140844B00;
struct Models_140844B00;
struct JsonRef_140844E60;
struct Models_140844E60;
struct JsonRef_1408451C0;
struct Models_1408451C0;
struct JsonRef_140845700;
struct Models_140845700;
struct JsonRef_140845A50;
struct JsonRef_140845E30;
struct Models_140845E30;
struct JsonRef_1408461F0;
struct Models_1408461F0;

// Each loads the files that its own list in the model's data names. None of them reads its second argument.
void sub_0000000140844460(const char* szPath, void* pUnused, const JsonRef_140844460& tJson, ModelList_140840970* pModels);   // 0x0000000140844460
void sub_00000001408447A0(const char* szPath, void* pUnused, const JsonRef_1408447A0& tJson, Models_1408447A0** ppModels);   // 0x00000001408447A0
void sub_0000000140844B00(const char* szPath, void* pUnused, const JsonRef_140844B00& tJson, Models_140844B00** ppModels);   // 0x0000000140844B00
void sub_0000000140844E60(const char* szPath, void* pUnused, const JsonRef_140844E60& tJson, Models_140844E60** ppModels);   // 0x0000000140844E60
void sub_00000001408451C0(const char* szPath, void* pUnused, const JsonRef_1408451C0& tJson, Models_1408451C0** ppModels);   // 0x00000001408451C0
void sub_0000000140845700(const char* szPath, void* pUnused, const JsonRef_140845700& tJson, Models_140845700** ppModels);   // 0x0000000140845700
void sub_0000000140845A50(const char* szPath, void* pUnused, const JsonRef_140845A50& tJson, Loader_140845A50* pLoader);   // 0x0000000140845A50
void sub_0000000140845E30(const char* szPath, void* pUnused, const JsonRef_140845E30& tJson, Models_140845E30** ppModels);   // 0x0000000140845E30
void sub_00000001408461F0(const char* szPath, void* pUnused, const JsonRef_1408461F0& tJson, Models_1408461F0** ppModels);   // 0x00000001408461F0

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
// 0x0000000140840690
void sub_0000000140840690(const char* szPath, const JsonRef_140840690& tJson)
{
    const Acquired_14083F070 tAcquired = sub_0000000140840520(szPath);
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
        ModelList_140840970 tList = { pModels, bPlayer };
        sub_0000000140844460(szPath, nullptr, reinterpret_cast<const JsonRef_140844460&>(tJson), &tList);
    }
    {
        Models_1408447A0* p = static_cast<Models_1408447A0*>(pModels);
        sub_00000001408447A0(szPath, nullptr, reinterpret_cast<const JsonRef_1408447A0&>(tJson), &p);
    }
    {
        Models_140844B00* p = static_cast<Models_140844B00*>(pModels);
        sub_0000000140844B00(szPath, nullptr, reinterpret_cast<const JsonRef_140844B00&>(tJson), &p);
    }
    {
        Models_140844E60* p = static_cast<Models_140844E60*>(pModels);
        sub_0000000140844E60(szPath, nullptr, reinterpret_cast<const JsonRef_140844E60&>(tJson), &p);
    }
    {
        Models_1408451C0* p = static_cast<Models_1408451C0*>(pModels);
        sub_00000001408451C0(szPath, nullptr, reinterpret_cast<const JsonRef_1408451C0&>(tJson), &p);
    }
    {
        Models_140845700* p = static_cast<Models_140845700*>(pModels);
        sub_0000000140845700(szPath, nullptr, reinterpret_cast<const JsonRef_140845700&>(tJson), &p);
    }
    {
        Loader_140845A50 tLoader = { static_cast<Models_140845A50*>(pModels), bPreset };
        sub_0000000140845A50(szPath, nullptr, reinterpret_cast<const JsonRef_140845A50&>(tJson), &tLoader);
    }
    {
        Models_140845E30* p = static_cast<Models_140845E30*>(pModels);
        sub_0000000140845E30(szPath, nullptr, reinterpret_cast<const JsonRef_140845E30&>(tJson), &p);
    }
    {
        Models_1408461F0* p = static_cast<Models_1408461F0*>(pModels);
        sub_00000001408461F0(szPath, nullptr, reinterpret_cast<const JsonRef_1408461F0&>(tJson), &p);
    }
}
