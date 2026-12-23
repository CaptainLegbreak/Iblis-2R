struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline void FreeText(char* pText)
{
    sub_0000000140BB4BD0()->Free(pText);
}

struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
    ~String_140035890()
    {
        if (!bNotOwned)
            FreeText(pData);
    }
};
String_140035890* sub_000000014005EE10(String_140035890* pString, const char* pFormat, ...);   // 0x000000014005EE10

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
const char* sub_000000014015B830(unsigned int nCommand, int nSlot, int nFlags);   // 0x000000014015B830

#pragma pack(push, 2)
struct Binding
{
    unsigned action;                        // 0x00
    unsigned short key;                     // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)
extern Binding g_00000001419E95F0[138];   // 0x00000001419E95F0

struct Command_140CBEF80
{
    unsigned int nCommand;                  // 0x00
    char pad04[0x0C];
};
extern const Command_140CBEF80 g_00000001416B2D18[];   // 0x00000001416B2D18

static __forceinline Binding* FindBinding_140CC6290(unsigned int nCommand, unsigned int nSlot)
{
    Binding* pEntries = g_00000001419E95F0;
    for (int i = 0; i < 138; ++i)
    {
        Binding* p = &pEntries[i];
        if (p->action == nCommand && p->mode == nSlot)
            return p;
    }
    return nullptr;
}

struct Button_140CC6290
{
    char pad000[0xA88];
    int nIndex;                             // 0xA88
    char padA8C[4];
    const char* pText;                      // 0xA90
    unsigned long long nTextLength;         // 0xA98
    char padAA0[0x30];
    String_140035890 tOther;                // 0xAD0
    char padAF8[8];
    bool bOther;                            // 0xB00

    String_140035890 sub_0000000140CC6290();
};

// The button's tooltip: its other text when that is chosen and not empty, otherwise its text, followed by the primary
// and the secondary hotkey of its command when bound (command 0x45 has none).
// 0x0000000140CC6290
String_140035890 Button_140CC6290::sub_0000000140CC6290()
{
    if (bOther && tOther.nSize != 0)
    {
        String_140035890 tText(tOther);
        return tText;
    }
    String_140035890 tResult(pText, nTextLength);
    unsigned int nCommand = g_00000001416B2D18[nIndex].nCommand;
    if (nCommand != 0x45)
    {
        StringView_1401EB9D0 tKey("minipanelspecial", 0x10);
        const char* szFormat = (const char*)sub_00000001404C3C50(&tKey);
        Binding* pPrimary = FindBinding_140CC6290(nCommand, 1);
        if (pPrimary && pPrimary->key != 0xFFFF)
            sub_000000014005EE10(&tResult, szFormat, sub_000000014015B830(nCommand, 1, 0));
        Binding* pSecondary = FindBinding_140CC6290(nCommand, 0);
        if (pSecondary && pSecondary->key != 0xFFFF)
            sub_000000014005EE10(&tResult, szFormat, sub_000000014015B830(nCommand, 0, 0));
    }
    return tResult;
}
