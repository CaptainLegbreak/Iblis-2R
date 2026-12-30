struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct StringData_140C38140
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Release()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct String_1400357E0 : StringData_140C38140
{
    char aInline[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0() { Release(); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct BigString_CBDF60 : StringData_140C38140
{
    char aInline[0xA0];                     // 0x18
    ~BigString_CBDF60() { Release(); }
};
struct Record_CBDF60
{
    char pad000[0x50];
    String_1400357E0 tName;                 // 0x050
    int n078;                               // 0x078
    BigString_CBDF60 tText;                 // 0x080
    char pad138[0xB0];

    Record_CBDF60(const Record_CBDF60& tOther) noexcept;   // 0x0000000140C42D80
};
struct Records_140C38140
{
    Record_CBDF60* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_0000000140C97010(Records_140C38140* pRecords, Record_CBDF60* pRecord);   // 0x0000000140C97010
struct ListOwner_140C38140
{
    char pad000[0x200];
    Records_140C38140* pRecords;            // 0x200
};
struct Widget_140C38140
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // 0x10

    char pad008[0x48];
    bool bActive;                           // 0x050
    char pad051[7];
    Widget_140C38140** ppChildren;          // 0x058
    unsigned long long nChildren;           // 0x060
};
struct Entry_140C38140 : Widget_140C38140
{
    char pad068[0x4F4];
    int nIndex;                             // 0x55C
    char pad560[0x10];
    String_1400357E0 tTooltip;              // 0x570
    char pad598[8];
    ListOwner_140C38140* pOwner;            // 0x5A0
    char pad5A8[0x288];
    bool bTooltipReady;                     // 0x830
    char pad831[0x87];
    int n8B8;                               // 0x8B8
};
struct Input_140C38140
{
    char pad000[0x178];
    Widget_140C38140* pFocused;             // 0x178
    char pad180[0x10];
    Widget_140C38140* pHovered;             // 0x190
};
struct UI
{
    char pad000[0xD0];
    Input_140C38140* pInput;                // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline String_1400357E0 GetName(Records_140C38140* pRecords, int nIndex)
{
    if (nIndex >= 0 && (unsigned long long)(long long)nIndex < pRecords->nSize)
    {
        Record_CBDF60 tRecord(pRecords->pData[nIndex]);
        sub_0000000140C97010(pRecords, &tRecord);
        return String_1400357E0(tRecord.tName.pData, tRecord.tName.nSize);
    }
    return String_1400357E0(g_0000000141568C30, 0);
}
inline bool IsFocused(Widget_140C38140* p) { return g_0000000141E076A8->pInput->pFocused == p; }
inline bool IsHovered(Widget_140C38140* p) { return g_0000000141E076A8->pInput->pHovered == p; }
inline void UpdateChildren(Widget_140C38140* pWidget)
{
    if (!pWidget->bActive)
        return;
    Widget_140C38140** ppChild = pWidget->ppChildren;
    for (Widget_140C38140** ppEnd = pWidget->ppChildren + pWidget->nChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }
}

// Gives a chronicle entry the text of its tooltip the first time it is pointed at, then updates its children.
// 0x0000000140C38140
void sub_0000000140C38140(Entry_140C38140* pEntry)
{
    if (pEntry->n8B8 != 0 && (IsFocused(pEntry) || IsHovered(pEntry)) && !pEntry->bTooltipReady)
    {
        const int nIndex = pEntry->nIndex;
        if (ListOwner_140C38140* pOwner = pEntry->pOwner)
        {
            if (Records_140C38140* pRecords = pOwner->pRecords)
            {
                const String_1400357E0 tName = GetName(pRecords, nIndex);
                pEntry->tTooltip.assign(tName.pData, tName.nSize);
            }
        }
        pEntry->bTooltipReady = true;
    }
    UpdateChildren(pEntry);
}
