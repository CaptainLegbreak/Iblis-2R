// iblis: std:c++17
// Creates a stats panel object, then names it: its "name" entry gets the given text with the "Stats." prefix stripped, and its style is set to "Stats.Generic".
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                                // 0x18

    String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct View_14131F550
{
    const char* pData;
    unsigned long long nSize;
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

const View_14131F550* sub_00000001404C4530(const String_140035890* pText, const View_14131F550* pPrefix, const View_14131F550* pSuffix);   // 0x00000001404C4530
// iblis: differs open callee; prototype read from this call site
void sub_0000000140069E00(void* pString, const char* pData, unsigned long long nLength);   // 0x0000000140069E00

struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0

struct Panel_14131F550
{
    char _pad0[0xD8];
    char tProperties[0xF8 - 0xD8];          // 0x0D8
    char sStyle[0x20];                      // 0x0F8
};

struct Ref_14131F550
{
    Panel_14131F550* pPanel;                // 0x00
    void* pControl;                         // 0x08
};

struct Factory_141320630;
Factory_141320630* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs called here without an argument, as LTCG left it; the other units pass the unused object
void sub_0000000141320630(Factory_141320630* pFactory, const View_14131F550* pName, void* pParent, void* pUnused, int nKind, Ref_14131F550* pResult);   // 0x0000000141320630
// iblis: differs open callee; prototype read from this call site

// 0x000000014131F550
Ref_14131F550* sub_000000014131F550(Ref_14131F550* pResult, const View_14131F550* pName, void* pUnused, void* pParent)
{
    pResult->pPanel = nullptr;
    pResult->pControl = nullptr;
    Factory_141320630* pFactory = sub_000000014131BF80();
    sub_0000000141320630(pFactory, pName, pParent, nullptr, 0x18, pResult);
    {
        String_140035890 sName(pName->pData, pName->nSize);
        const View_14131F550 tSuffix = { g_00000001415F6C40, 0 };
        const View_14131F550 tPrefix = { "Stats.", 6 };
        const View_14131F550* pShort = sub_00000001404C4530(&sName, &tPrefix, &tSuffix);
        Panel_14131F550* pPanel = pResult->pPanel;
        char* pProperties = pPanel->tProperties;
        String_140035890 sKey("name", 4);
        String_140C03CC0* pEntry = sub_0000000140C03CC0((Map_140C03CC0*)pProperties, (const String_140CA9E50*)&sKey);
        sub_0000000140069E00(pEntry, pShort->pData, pShort->nSize);
    }
    sub_0000000140069E00(pResult->pPanel->sStyle, "Stats.Generic", 0xD);
    return pResult;
}
