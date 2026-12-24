struct String_1410546A0
{
    char unk0x00[0x10];
    unsigned int nLength : 30;              // 0x10
    unsigned int bFlag30 : 1;
    unsigned int bHeap : 1;
    char unk0x14[0x0C];
    union
    {
        char aBuffer[0x10];                 // 0x20
        char* pHeap;                        // 0x20
    };

    const char* Data() const
    {
        const char* p = aBuffer;
        if (bHeap)
            p = *(const char* const*)p;
        return p;
    }
    unsigned int Length() const { return nLength; }
};

struct StringRef_1410546A0
{
    String_1410546A0* pString;
};

struct Resource_1410546A0
{
    void* pObject;
    Resource_1410546A0() : pObject(nullptr) {}
    ~Resource_1410546A0();
};

struct Extension_1410546A0
{
    const char* pText;
    unsigned int nLength;

    Extension_1410546A0() : pText(nullptr), nLength(0) {}
    Extension_1410546A0(const char* p, unsigned int n) : pText(p), nLength(n) {}
};

struct ILoaderBase_1410546A0
{
    virtual void Slot0();
    virtual bool CanLoad(const Extension_1410546A0* pExtension);
    virtual Resource_1410546A0 Load(void* pContext, const StringRef_1410546A0& tPath, bool bFlag, void* pArg5, void* pArg6);
};

struct ILoaderLink_1410546A0
{
    virtual void Slot0();
};

struct Loader_1410546A0 : ILoaderBase_1410546A0, ILoaderLink_1410546A0
{
    char unk0x10[0x30];
    int nKind;                              // 0x40
};

struct LoaderManager_1410546A0
{
    char unk0x00[0x18];
    ILoaderLink_1410546A0** ppLoaders;      // 0x18
    unsigned int nLoaders;                  // 0x20

    Resource_1410546A0 Open(void* pContext, const StringRef_1410546A0& tPath, void* pArg5, void* pArg6);
};

inline Extension_1410546A0 GetExtension_1410546A0(const char* pText, unsigned int nLength)
{
    for (unsigned int i = nLength; i != 0; --i)
    {
        char c = pText[i - 1];
        if (c == '.')
            return Extension_1410546A0(pText + i, nLength - i);
        if (c == '/' || c == '\\')
            break;
    }
    return Extension_1410546A0();
}

// Picks the first kind-1 loader that accepts the path's extension and lets it load the file; empty when none does.
// 0x00000001410546A0
Resource_1410546A0 LoaderManager_1410546A0::Open(void* pContext, const StringRef_1410546A0& tPath, void* pArg5, void* pArg6)
{
    String_1410546A0* pString = tPath.pString;
    if (pString)
    {
        const char* pText = pString->Data();
        if (pText && *pText)
        {
            Extension_1410546A0 tExtension = GetExtension_1410546A0(pString->Data(), pString->Length());
            for (unsigned int i = 0; i < nLoaders; ++i)
            {
                Loader_1410546A0* pLoader = static_cast<Loader_1410546A0*>(ppLoaders[i]);
                if (pLoader->nKind == 1 && pLoader->CanLoad(&tExtension) == true)
                    return pLoader->Load(pContext, tPath, true, pArg5, pArg6);
            }
        }
    }
    return Resource_1410546A0();
}
