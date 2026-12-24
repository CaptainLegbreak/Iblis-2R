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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                                // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct View_141298AF0
{
    const char* pData;
    unsigned long long nSize;
};

const View_141298AF0* sub_00000001404785B0(const String_1400357E0* pText, const View_141298AF0* pPrefix, const View_141298AF0* pSuffix);   // 0x00000001404785B0
// iblis: differs open callee; prototype read from this call site

struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240

struct Panel_141298AF0
{
    char _pad0[0xD8];
    char tProperties[0xF8 - 0xD8];          // 0x0D8
    char sStyle[0x20];                      // 0x0F8
};

struct Ref_141298AF0
{
    Panel_141298AF0* pPanel;                // 0x00
    void* pControl;                         // 0x08
};

struct Factory_141299620;
Factory_141299620* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs called here without an argument, as LTCG left it; the other units pass the unused object
void sub_0000000141299620(Factory_141299620* pFactory, const View_141298AF0* pName, void* pParent, void* pUnused, int nKind, Ref_141298AF0* pResult);   // 0x0000000141299620
// iblis: differs open callee; prototype read from this call site

// 0x0000000141298AF0
Ref_141298AF0* sub_0000000141298AF0(Ref_141298AF0* pResult, const View_141298AF0* pName, void* pUnused, void* pParent)
{
    pResult->pPanel = nullptr;
    pResult->pControl = nullptr;
    Factory_141299620* pFactory = sub_00000001412959D0();
    sub_0000000141299620(pFactory, pName, pParent, nullptr, 0x18, pResult);
    {
        String_1400357E0 sName(pName->pData, pName->nSize);
        const View_141298AF0 tSuffix = { "", 0 };
        const View_141298AF0 tPrefix = { "Stats.", 6 };
        const View_141298AF0* pShort = sub_00000001404785B0(&sName, &tPrefix, &tSuffix);
        Panel_141298AF0* pPanel = pResult->pPanel;
        char* pProperties = pPanel->tProperties;
        String_1400357E0 sKey("name", 4);
        String_140B89240* pEntry = sub_0000000140B89240((Map_140B89240*)pProperties, (const String_140C2E2D0*)&sKey);
        ((String_1400357E0*)pEntry)->assign(pShort->pData, pShort->nSize);
    }
    ((String_1400357E0*)(pResult->pPanel->sStyle))->assign("Stats.Generic", 0xD);
    return pResult;
}
