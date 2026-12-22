// 0x0000000140CF2080  selects an entry in a list panel: stores it, refreshes the panel and passes its text on
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct StringView_140CF2080
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08

    StringView_140CF2080(const String_140035890& tString) : pData(tString.pData), nSize(tString.nSize) {}
};

struct Entry_140CF2080
{
    char pad00[8];
    const char* pText;              // 0x08
    unsigned long long nLength;     // 0x10
};

struct Selection_140CF2080
{
    Entry_140CF2080* pEntry;        // 0x00
};
void sub_0000000140D1D2B0(Selection_140CF2080* pSelection);   // 0x0000000140D1D2B0

struct Label_140CF2080;
void sub_0000000140682400(Label_140CF2080* pLabel, const StringView_140CF2080* pText);   // 0x0000000140682400
struct List_140CF2080;
struct Widget;
void sub_000000014066A700(Widget* pList, int nIndex, int nFlags);   // 0x000000014066A700

struct sub_0000000140CF21A0_Obj;
void sub_0000000140CF21A0(sub_0000000140CF21A0_Obj* pThis);   // 0x0000000140CF21A0

struct Panel_140CF2080
{
    char pad000[0x168];
    Selection_140CF2080* pSelection;        // 0x168
    char pad170[0x3E0 - 0x170];
    List_140CF2080* pList;                  // 0x3E0
    Label_140CF2080* pLabel;                // 0x3E8

    void Select(Entry_140CF2080* pEntry, int nIndex);
    void SetLabel(const Entry_140CF2080* pEntry)
    {
        if (Label_140CF2080* pTarget = pLabel)
        {
            String_140035890 tText(pEntry->pText, pEntry->nLength);
            StringView_140CF2080 tView(tText);
            sub_0000000140682400(pTarget, &tView);
        }
    }
    void sub_0000000140CF28B0(int nIndex);   // 0x0000000140CF28B0
    void sub_0000000140CF2200(int nSide);    // 0x0000000140CF2200
    void sub_000000014066E600();             // 0x000000014066E600
};

// 0x0000000140CF2080
void Panel_140CF2080::Select(Entry_140CF2080* pEntry, int nIndex)
{
    Selection_140CF2080* pCurrent = pSelection;
    if (!pCurrent || !pEntry)
        return;
    pCurrent->pEntry = pEntry;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nIndex) { _ReadWriteBarrier(); }

    sub_0000000140D1D2B0(pCurrent);
    sub_0000000140CF28B0(nIndex);
    sub_0000000140CF21A0(reinterpret_cast<sub_0000000140CF21A0_Obj*>(this));
    SetLabel(pEntry);
    if (pList)
    {
        sub_000000014066A700(reinterpret_cast<Widget*>(pList), nIndex, 0);
        sub_0000000140CF2200(0);
        sub_0000000140CF2200(1);
    }
    sub_000000014066E600();
}
