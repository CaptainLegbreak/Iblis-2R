// 0x0000000140093560  loads the "Settings" document from the settings store and reads it into the given settings
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140093560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Document_140093560
{
    void* pObject;                          // 0x00
    RefCount_140093560* pRefCount;          // 0x08
    char aExtra[8];                         // 0x10

    ~Document_140093560()
    {
        RefCount_140093560* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Settings_140093560
{
    char pad00[0x18];
    bool bLoaded;                           // 0x18
};

struct Reader_140093560
{
    void* pObject;                          // 0x00
    RefCount_140093560* pRefCount;          // 0x08
    char aExtra[8];                         // 0x10
    bool bOwned;                            // 0x18

    Reader_140093560(Document_140093560&& tDocument, bool bOwnedIn)
        : pObject(tDocument.pObject), pRefCount(tDocument.pRefCount), bOwned(bOwnedIn)
    {
        *(void**)aExtra = *(void**)tDocument.aExtra;
        tDocument.pObject = nullptr;
        tDocument.pRefCount = nullptr;
    }
    ~Reader_140093560();   // 0x0000000140095950
    void sub_00000001400967B0(Settings_140093560* pSettings);   // 0x00000001400967B0
};

struct Store_140093560
{
    Document_140093560 sub_00000001407CB8B0(int nFlags, const char* szName);   // 0x00000001407CB8B0
};
Store_140093560* sub_00000001407CA910();   // 0x00000001407CA910

// 0x0000000140093560
Settings_140093560* sub_0000000140093560(Settings_140093560* pSettings)
{
    pSettings->bLoaded = false;
    Document_140093560 tDocument = sub_00000001407CA910()->sub_00000001407CB8B0(0, "Settings");
    {
        Reader_140093560 tReader(static_cast<Document_140093560&&>(tDocument), true);
        tReader.sub_00000001400967B0(pSettings);
    }
    return pSettings;
}
