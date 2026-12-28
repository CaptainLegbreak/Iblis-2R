#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                             // 0x00
    unsigned long long nSize;                // 0x08
    unsigned long long capacity;            // 0x10  top bit: pData is the local buffer
    char buffer[16];                        // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = buffer;
        capacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!(capacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

String_1400357E0* sub_0000000140084AD0(String_1400357E0* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
// iblis: differs the text and the result are strings here

struct Element_140085EA0
{
    char aData[0x108];
};
void sub_0000000140085EA0(Element_140085EA0* pFirst, Element_140085EA0* pLast);   // 0x0000000140085EA0

struct Entries_140083490
{
    Element_140085EA0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: not owned

    __forceinline Entries_140083490() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Entries_140083490() { Clear(); }
    __forceinline void Clear()
    {
        sub_0000000140085EA0(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The entries of a filter file and its name.
struct Filter_140086290
{
    Entries_140083490 tEntries;             // 0x00
    String_1400357E0 tName;                 // 0x18

    __forceinline Filter_140086290() {}
};
Filter_140086290* sub_0000000140086290(Filter_140086290* self, const Filter_140086290* source);   // 0x0000000140086290
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140083490(Filter_140086290* pThis);   // 0x0000000140083490
// iblis: differs the same object, seen through the types this unit names

typedef unsigned long long U64;
U64 sub_000000014005FAB0(const char* pString, U64 nHash);   // 0x000000014005FAB0
struct Widget;
struct WidgetEvent
{
    U64 id;                            // 0x00
    U64 nId;                            // 0x08
};
void sub_0000000140C6BB70(Widget*, WidgetEvent*);   // 0x0000000140C6BB70
struct Input_140C6BD90;
void sub_0000000140C6BD90(Input_140C6BD90* p);   // 0x0000000140C6BD90
struct Object_140C4D2B0;
struct Panel_140C4DD00
{
    void sub_0000000140C4DD00();   // 0x0000000140C4DD00
};
bool sub_0000000140152D30(const String_1400357E0* pText, Entries_140083490* pResult);   // 0x0000000140152D30
// iblis: differs the same text and entries, under the types this unit owns
struct Entry_140C94E00;
struct Store_140C94E00
{
    bool Add(Entry_140C94E00* pEntry);   // 0x0000000140C94E00
};
struct Modal_140C37450
{
    char pad000[0x1A0];
    Object_140C4D2B0* pRow;                 // 0x1A0
    Store_140C94E00* pFilters;            // 0x1A8
    String_1400357E0 tText;                 // 0x1B0

    void OnMessage(WidgetEvent* pEvent);
};
void sub_0000000140C375D0(Modal_140C37450* pModal);   // 0x0000000140C375D0

// Reads the filters of the text in the box, or drops them.
// 0x0000000140C37450
void Modal_140C37450::OnMessage(WidgetEvent* pEvent)
{
    if (pEvent->id == sub_000000014005FAB0("ootFilterModalMessage", 0xaf64014c86022b6bull))
    {
        switch (pEvent->nId)
        {
        case 0x2444b27d6083961ull:
        {
            Filter_140086290 tFilter;
            if (sub_0000000140152D30(&tText, &tFilter.tEntries) && pFilters->Add(reinterpret_cast<Entry_140C94E00*>(&tFilter)) && pRow)
            {
                reinterpret_cast<Panel_140C4DD00*>(pRow)->sub_0000000140C4DD00();
                sub_0000000140C6BD90(reinterpret_cast<Input_140C6BD90*>(this));
            }
            tText.pData[0] = 0;
            tText.nSize = 0;
            break;
        }
        case 0xa2bb52a43c1ed8d6ull:
            sub_0000000140C375D0(this);
            break;
        }
    }
    else
        sub_0000000140C6BB70(reinterpret_cast<Widget*>(this), pEvent);
}
