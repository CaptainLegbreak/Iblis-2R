struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength); // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10  top bit: pData is the local buffer
    char aBuffer[16];             // 0x18

    String_1400357E0() = default;
    __forceinline String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Item_140C50850
{
    char pad000[0x7A0];
    String_1400357E0 tText; // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;   // 0x90E
    bool bSelectionValid; // 0x90F
    char pad910[8];
    String_1400357E0 tSelection; // 0x918

    String_1400357E0 GetText() const
    {
        const String_1400357E0* p;
        if (!bHasSelection || (p = &tSelection, !bSelectionValid))
            p = &tText;
        return *p;
    }
};

struct Entry_140C50850
{
    void* p00;
    unsigned long long nValue; // 0x08
};

struct Table_140C50850;
Entry_140C50850* sub_000000014011A2A0(Table_140C50850* pTable, String_1400357E0* pKey); // 0x000000014011A2A0

struct Control;
void sub_00000001405FE7B0(Control* pControl); // 0x00000001405FE7B0
void sub_00000001405FE710(Control* pControl); // 0x00000001405FE710

struct Marker_140C50850
{
    char pad000[0x57A];
    bool inactive; // 0x57A
};

struct Panel_140C50850
{
    char pad000[0x1A8];
    Table_140C50850** ppTable; // 0x1A8
    char pad1B0[8];
    Item_140C50850* pItem;     // 0x1B8
    Marker_140C50850* pMarker; // 0x1C0
};

// Looks the item's name (or its alias, when it has one in use) up in the table and shows the marker when the
// entry's value is at least 32, hiding it otherwise.
// 0x0000000140C50850
void sub_0000000140C50850(Panel_140C50850* pThis)
{ Panel_140C50850* k_pThis = pThis;
    if (!k_pThis->pMarker)
        return;
    Item_140C50850*& pItem = *(Item_140C50850**)&pThis; pItem = k_pThis->pItem;
    if (!pItem)
        return;
    Table_140C50850** ppTable = k_pThis->ppTable;
    int nOffset = pItem->bHasSelection && pItem->bSelectionValid ? 0x918 : 0x7A0;
    const String_1400357E0* pName = reinterpret_cast<const String_1400357E0*>(reinterpret_cast<const char*>(pItem) + nOffset);
    Entry_140C50850* pEntry;
    {
        String_1400357E0 tKey = *pName;
        pEntry = sub_000000014011A2A0(*ppTable, &tKey);
    }
    if (!pEntry)
        return;
    Marker_140C50850* pMarker = k_pThis->pMarker;
    if (pEntry->nValue >= 0x20)
    {
        pMarker->inactive = true;
        sub_00000001405FE710(reinterpret_cast<Control*>(pMarker));
    }
    else
    {
        pMarker->inactive = false;
        sub_00000001405FE7B0(reinterpret_cast<Control*>(pMarker));
    }
}
