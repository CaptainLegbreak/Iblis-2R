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
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890() = default;
    __forceinline String_140035890(const String_140035890& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};


struct Item_140CCB870
{
    char pad000[0x7A0];
    String_140035890 tText;                 // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;                     // 0x90E
    bool bSelectionValid;                   // 0x90F
    char pad910[8];
    String_140035890 tSelection;            // 0x918

    String_140035890 GetText() const
    {
        const String_140035890* p;
        if (!bHasSelection || (p = &tSelection, !bSelectionValid))
            p = &tText;
        return *p;
    }
};

struct Entry_140CCB870
{
    void* p00;
    unsigned long long nValue;              // 0x08
};

struct Table_140CCB870;
Entry_140CCB870* sub_000000014013F6E0(Table_140CCB870* pTable, String_140035890* pKey);   // 0x000000014013F6E0

struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

struct Marker_140CCB870
{
    char pad000[0x57A];
    bool inactive;                          // 0x57A
};

struct Panel_140CCB870
{
    char pad000[0x1A8];
    Table_140CCB870** ppTable;              // 0x1A8
    char pad1B0[8];
    Item_140CCB870* pItem;                  // 0x1B8
    Marker_140CCB870* pMarker;              // 0x1C0
};

// Looks the item's name (or its alias, when it has one in use) up in the table and shows the marker when the
// entry's value is at least 32, hiding it otherwise.
// 0x0000000140CCB870
void sub_0000000140CCB870(Panel_140CCB870* pThis)
{
    if (!pThis->pMarker)
        return;
    Item_140CCB870* pItem = pThis->pItem;
    if (!pItem)
        return;
    Table_140CCB870** ppTable = pThis->ppTable;
    int nOffset = pItem->bHasSelection && pItem->bSelectionValid ? 0x918 : 0x7A0;
    const String_140035890* pName = reinterpret_cast<const String_140035890*>(reinterpret_cast<const char*>(pItem) + nOffset);
    Entry_140CCB870* pEntry;
    {
        String_140035890 tKey = *pName;
        pEntry = sub_000000014013F6E0(*ppTable, &tKey);
    }
    if (!pEntry)
        return;
    Marker_140CCB870* pMarker = pThis->pMarker;
    if (pEntry->nValue >= 0x20)
    {
        pMarker->inactive = true;
        sub_000000014066E050(reinterpret_cast<Control*>(pMarker));
    }
    else
    {
        pMarker->inactive = false;
        sub_000000014066E0F0(reinterpret_cast<Control*>(pMarker));
    }
}
