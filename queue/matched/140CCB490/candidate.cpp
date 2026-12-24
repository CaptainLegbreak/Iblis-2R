// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_00000001404C3C50(&tKey); }
void sub_0000000140675870();   // 0x0000000140675870
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
    // iblis: differs the class is named after the widget here
    __forceinline void SetText(StringView tNew) { tText.assign(tNew.pData, tNew.nSize); sub_00000001406770C0(); }
};
// A string another function fills in; destroyed like any string.
struct Uninitialized
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline Uninitialized() {}
    __forceinline ~Uninitialized() { if (!bNotOwned) { char* const p = pData; sub_0000000140BB4BD0()->Free(p); } }
};
struct HashMap_14016E920;
int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey);   // 0x000000014016E920
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct Owner_140D17AB0
{
    Uninitialized sub_0000000140D17AB0(unsigned long long nIndex);   // 0x0000000140D17AB0
    // iblis: differs a member that returns the string by value: the result is bound to a reference below
};
struct Entry_14005CC30;
struct Array_14005CC30
{
    Entry_14005CC30* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Lines_140CC8F10 : Array_14005CC30
{
    Lines_140CC8F10() { pEntries = nullptr; nCount = 0; nCapacity = 0; }
    ~Lines_140CC8F10() { sub_000000014005CC30(this); }
};

struct TextList_1406C6000;
struct List_1406C6000;
void sub_00000001406C6000(List_1406C6000* pThis, const TextList_1406C6000* pLines);   // 0x00000001406C6000
struct Screen_1406C5B80;
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170

struct SourceRef_140CC8F10
{
    void* pSource;                      // 0x00

    void sub_0000000140D173A0(Lines_140CC8F10* pLines, bool* pMode);   // 0x0000000140D173A0
};

struct Panel_140CCB870;
void sub_0000000140CCB870(Panel_140CCB870* pThis);   // 0x0000000140CCB870
struct LootFilterCopyRuleModal
{
    char unk0x000[0x1A8];
    Owner_140D17AB0* m_lootFilter;          // 0x1A8
    TextBoxWidget* m_labelTextBox;          // 0x1B0
    List_1406C6000* m_profileDropdownWidget; // 0x1B8
    char unk0x1C0[8];
    long long m_ruleIndex;                  // 0x1C8

    void OnOpen();
};

// The modal opens: names the chosen rule and lists the profiles it can be copied to.
// 0x0000000140CCB490
void LootFilterCopyRuleModal::OnOpen()
{
    sub_0000000140675870();
    m_ruleIndex = sub_000000014016E920((HashMap_14016E920*)g_0000000141EF6918, 0x51F42ADB06DE3BB9ull);
    const Uninitialized& ruleName = m_lootFilter->sub_0000000140D17AB0(m_ruleIndex);
    if (m_labelTextBox)
    {
        String_140035890 tLabel;
        sub_000000014005EDE0(&tLabel, Localize({ "LootFilterCopyRuleLabel", 23 }), ruleName.pData);
        m_labelTextBox->SetText({ tLabel.pData, tLabel.nSize });
    }
    if (m_profileDropdownWidget && m_lootFilter)
    {
        Lines_140CC8F10 tLines;
        bool bMode = false;
        ((SourceRef_140CC8F10*)m_lootFilter)->sub_0000000140D173A0(&tLines, &bMode);
        sub_00000001406C6000(m_profileDropdownWidget, reinterpret_cast<TextList_1406C6000*>(&tLines));
        sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(m_profileDropdownWidget), bMode);
        sub_0000000140CCB870((Panel_140CCB870*)this);
    }
}
