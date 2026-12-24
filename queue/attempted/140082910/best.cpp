// 0x0000000140082910  loads the "Settings" document from the settings store and reads it into the given settings
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140082910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Document_140082910
{
    void* pObject;                          // 0x00
    RefCount_140082910* pRefCount;          // 0x08
    char aExtra[8];                         // 0x10

    ~Document_140082910()
    {
        RefCount_140082910* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Settings_140082910
{
    char pad00[0x18];
    bool bLoaded;                           // 0x18
};

struct Reader_140082910
{
    void* pObject;                          // 0x00
    RefCount_140082910* pRefCount;          // 0x08
    char aExtra[8];                         // 0x10
    bool bOwned;                            // 0x18

    Reader_140082910(Document_140082910&& tDocument, bool bOwnedIn)
        : pObject(tDocument.pObject), pRefCount(tDocument.pRefCount), bOwned(bOwnedIn)
    {
        *(void**)aExtra = *(void**)tDocument.aExtra;
        tDocument.pObject = nullptr;
        tDocument.pRefCount = nullptr;
    }
    ~Reader_140082910();   // 0x0000000140085030
    void sub_0000000140086160(Settings_140082910* pSettings);   // 0x0000000140086160
};

struct Store_140082910
{
    Document_140082910 sub_000000014075ABC0(int nFlags, const char* szName);   // 0x000000014075ABC0
};
Store_140082910* sub_0000000140759B70();   // 0x0000000140759B70

// 0x0000000140082910
Settings_140082910* sub_0000000140082910(Settings_140082910* pSettings)
{
    pSettings->bLoaded = false;
    Document_140082910 tDocument = sub_0000000140759B70()->sub_000000014075ABC0(0, "Settings");
    {
        Reader_140082910 tReader(static_cast<Document_140082910&&>(tDocument), true);
        tReader.sub_0000000140086160(pSettings);
    }
    return pSettings;
}
