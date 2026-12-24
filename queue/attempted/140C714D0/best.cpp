// 0x0000000140C714D0  selects an entry in a list panel: stores it, refreshes the panel and passes its text on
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct StringView_140C714D0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08

    StringView_140C714D0(const String_1400357E0& tString) : pData(tString.pData), nSize(tString.nSize) {}
};

struct Entry_140C714D0
{
    char pad00[8];
    const char* pText;              // 0x08
    unsigned long long nLength;     // 0x10
};

struct Selection_140C714D0
{
    Entry_140C714D0* pEntry;        // 0x00
};
void sub_0000000140C9A6A0(Selection_140C714D0* pSelection);   // 0x0000000140C9A6A0

struct Label_140C714D0;
void sub_0000000140612A50(Label_140C714D0* pLabel, const StringView_140C714D0* pText);   // 0x0000000140612A50
struct List_140C714D0;
struct Widget;
void sub_00000001405FADC0(Widget* pList, int nIndex, int nFlags);   // 0x00000001405FADC0

struct sub_0000000140C715E0_Obj;
void sub_0000000140C715E0(sub_0000000140C715E0_Obj* pThis);   // 0x0000000140C715E0

struct Panel_140C714D0
{
    char pad000[0x168];
    Selection_140C714D0* pSelection;        // 0x168
    char pad170[0x3E0 - 0x170];
    List_140C714D0* pList;                  // 0x3E0
    Label_140C714D0* pLabel;                // 0x3E8

    void Select(Entry_140C714D0* pEntry, int nIndex);
    void SetLabel(const Entry_140C714D0* pEntry)
    {
        if (Label_140C714D0* pTarget = pLabel)
        {
            String_1400357E0 tText(pEntry->pText, pEntry->nLength);
            StringView_140C714D0 tView(tText);
            sub_0000000140612A50(pTarget, &tView);
        }
    }
    void sub_0000000140C71EB0(int nIndex);   // 0x0000000140C71EB0
    void sub_0000000140C71640(int nSide);    // 0x0000000140C71640
    void sub_00000001405FECC0();             // 0x00000001405FECC0
};

// 0x0000000140C714D0
void Panel_140C714D0::Select(Entry_140C714D0* pEntry, int nIndex)
{
    Selection_140C714D0* pCurrent = pSelection;
    if (!pCurrent || !pEntry)
        return;
    pCurrent->pEntry = pEntry;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nIndex) { _ReadWriteBarrier(); }

    sub_0000000140C9A6A0(pCurrent);
    sub_0000000140C71EB0(nIndex);
    sub_0000000140C715E0(reinterpret_cast<sub_0000000140C715E0_Obj*>(this));
    SetLabel(pEntry);
    if (pList)
    {
        sub_00000001405FADC0(reinterpret_cast<Widget*>(pList), nIndex, 0);
        sub_0000000140C71640(0);
        sub_0000000140C71640(1);
    }
    sub_00000001405FECC0();
}
