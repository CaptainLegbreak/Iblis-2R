struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline void FreeText(char* pText)
{
    sub_0000000140B3AC60()->Free(pText);
}

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
    ~String_1400357E0()
    {
        if (!bNotOwned)
            FreeText(pData);
    }
};
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...);   // 0x000000014005ECC0

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
const char* sub_0000000140130810(unsigned int nCommand, int nSlot, int nFlags);   // 0x0000000140130810

#pragma pack(push, 2)
struct Binding
{
    unsigned action;                        // 0x00
    unsigned short key;                     // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)
extern Binding g_00000001418FA580[138];   // 0x00000001418FA580

struct Command_140C43DA0
{
    unsigned int nCommand;                  // 0x00
    char pad04[0x0C];
};
extern const Command_140C43DA0 g_00000001415CCDA8[];   // 0x00000001415CCDA8

static __forceinline Binding* FindBinding_140C4B040(unsigned int nCommand, unsigned int nSlot)
{
    Binding* pEntries = g_00000001418FA580;
    for (int i = 0; i < 138; ++i)
    {
        Binding* p = &pEntries[i];
        if (p->action == nCommand && p->mode == nSlot)
            return p;
    }
    return nullptr;
}

struct Button_140C4B040
{
    char pad000[0xA88];
    int nIndex;                             // 0xA88
    char padA8C[4];
    const char* pText;                      // 0xA90
    unsigned long long nTextLength;         // 0xA98
    char padAA0[0x30];
    String_1400357E0 tOther;                // 0xAD0
    char padAF8[8];
    bool bOther;                            // 0xB00

    String_1400357E0 sub_0000000140C4B040();
};

// The button's tooltip: its other text when that is chosen and not empty, otherwise its text, followed by the primary
// and the secondary hotkey of its command when bound (command 0x45 has none).
// 0x0000000140C4B040
String_1400357E0 Button_140C4B040::sub_0000000140C4B040()
{
    if (bOther && tOther.nSize != 0)
    {
        String_1400357E0 tText(tOther);
        return tText;
    }
    String_1400357E0 tResult(pText, nTextLength);
    unsigned int nCommand = g_00000001415CCDA8[nIndex].nCommand;
    if (nCommand != 0x45)
    {
        StringView_1401A9400 tKey("minipanelspecial", 0x10);
        const char* szFormat = (const char*)sub_0000000140477D70(&tKey);
        Binding* pPrimary = FindBinding_140C4B040(nCommand, 1);
        if (pPrimary && pPrimary->key != 0xFFFF)
            sub_000000014005ECC0(&tResult, szFormat, sub_0000000140130810(nCommand, 1, 0));
        Binding* pSecondary = FindBinding_140C4B040(nCommand, 0);
        if (pSecondary && pSecondary->key != 0xFFFF)
            sub_000000014005ECC0(&tResult, szFormat, sub_0000000140130810(nCommand, 0, 0));
    }
    return tResult;
}
