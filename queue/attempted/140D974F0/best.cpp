extern void* g_00000001417A7AF8[];   // 0x00000001417A7AF8

struct ListLink_140D974F0
{
    ListLink_140D974F0* pNext;
    ListLink_140D974F0* pPrev;

    ListLink_140D974F0() : pNext(this), pPrev(this) {}
};

struct List_140D974F0
{
    ListLink_140D974F0 tHead;
    unsigned long long nSize;

    List_140D974F0() : nSize(0) {}
};

struct IndexedList_140D974F0
{
    List_140D974F0 tList;
    int nIndex;

    IndexedList_140D974F0() : nIndex(-1) {}
};

struct Registry_140D974F0
{
    const void* pVTable;                // 0x000
    List_140D974F0 tFirst;              // 0x008
    void* p20;                          // 0x020
    IndexedList_140D974F0 tSecond;      // 0x028
    IndexedList_140D974F0 tThird;       // 0x048
    long long aUnknown068[0x1B];        // 0x068
    List_140D974F0 tLast;               // 0x140

    Registry_140D974F0();
};

void sub_0000000140D97560(Registry_140D974F0* pRegistry);   // 0x0000000140D97560

// Sets up the registry's empty lists (two with index -1), then finishes with 0x140D97560.
// 0x0000000140D974F0
Registry_140D974F0::Registry_140D974F0()
    : pVTable(g_00000001417A7AF8)
{
    sub_0000000140D97560(this);
}
