// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_0000000140477D70(&tKey); }
void sub_0000000140605FC0();   // 0x0000000140605FC0
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
    // iblis: differs the class is named after the widget here
    __forceinline void SetText(StringView tNew) { tText.assign(tNew.pData, tNew.nSize); sub_0000000140607800(); }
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
    __forceinline ~Uninitialized() { if (!bNotOwned) { char* const p = pData; sub_0000000140B3AC60()->Free(p); } }
};
struct HashMap_1401406C0;
int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey);   // 0x00000001401406C0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Owner_140C95070
{
    Uninitialized sub_0000000140C95070(unsigned long long nIndex);   // 0x0000000140C95070
    // iblis: differs a member that returns the string by value: the result is bound to a reference below
};
struct Entry_14005CC40;
struct Array_14005CC40
{
    Entry_14005CC40* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct Lines_140C4DD00 : Array_14005CC40
{
    Lines_140C4DD00() { pEntries = nullptr; nCount = 0; nCapacity = 0; }
    ~Lines_140C4DD00() { sub_000000014005CC40(this); }
};

struct TextList_140656720;
struct List_140656720;
void sub_0000000140656720(List_140656720* pThis, const TextList_140656720* pLines);   // 0x0000000140656720
struct Screen_1406562A0;
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890

struct SourceRef_140C4DD00
{
    void* pSource;                      // 0x00

    void sub_0000000140C94960(Lines_140C4DD00* pLines, bool* pMode);   // 0x0000000140C94960
};

struct Panel_140C50850;
void sub_0000000140C50850(Panel_140C50850* pThis);   // 0x0000000140C50850
struct LootFilterCopyRuleModal
{
    char unk0x000[0x1A8];
    Owner_140C95070* m_lootFilter;          // 0x1A8
    TextBoxWidget* m_labelTextBox;          // 0x1B0
    List_140656720* m_profileDropdownWidget; // 0x1B8
    char unk0x1C0[8];
    long long m_ruleIndex;                  // 0x1C8

    void OnOpen();
};

// The modal opens: names the chosen rule and lists the profiles it can be copied to.
// 0x0000000140C50470
void LootFilterCopyRuleModal::OnOpen()
{
    sub_0000000140605FC0();
    m_ruleIndex = sub_00000001401406C0((HashMap_1401406C0*)g_0000000141E076B0, 0x51F42ADB06DE3BB9ull);
    const Uninitialized& ruleName = m_lootFilter->sub_0000000140C95070(m_ruleIndex);
    if (m_labelTextBox)
    {
        String_1400357E0 tLabel;
        sub_0000000140084AD0(&tLabel, Localize({ "LootFilterCopyRuleLabel", 23 }), ruleName.pData);
        m_labelTextBox->SetText({ tLabel.pData, tLabel.nSize });
    }
    if (m_profileDropdownWidget && m_lootFilter)
    {
        Lines_140C4DD00 tLines;
        bool bMode = false;
        ((SourceRef_140C4DD00*)m_lootFilter)->sub_0000000140C94960(&tLines, &bMode);
        sub_0000000140656720(m_profileDropdownWidget, reinterpret_cast<TextList_140656720*>(&tLines));
        sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(m_profileDropdownWidget), bMode);
        sub_0000000140C50850((Panel_140C50850*)this);
    }
}
