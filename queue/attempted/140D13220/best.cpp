extern void* g_00000001416BA558[];   // 0x00000001416BA558

struct ListLink_140D13220
{
    ListLink_140D13220* pNext;
    ListLink_140D13220* pPrev;

    ListLink_140D13220() : pNext(this), pPrev(this) {}
};

struct List_140D13220
{
    ListLink_140D13220 tHead;
    unsigned long long nSize;

    List_140D13220() : nSize(0) {}
};

struct IndexedList_140D13220
{
    List_140D13220 tList;
    int nIndex;

    IndexedList_140D13220() : nIndex(-1) {}
};

struct Registry_140D13220
{
    const void* pVTable;                // 0x000
    List_140D13220 tFirst;              // 0x008
    void* p20;                          // 0x020
    IndexedList_140D13220 tSecond;      // 0x028
    IndexedList_140D13220 tThird;       // 0x048
    long long aUnknown068[0x1B];        // 0x068
    List_140D13220 tLast;               // 0x140

    Registry_140D13220();
};

void sub_0000000140D13290(Registry_140D13220* pRegistry);   // 0x0000000140D13290

// Sets up the registry's empty lists (two with index -1), then finishes with 0x140D13290.
// 0x0000000140D13220
Registry_140D13220::Registry_140D13220()
    : pVTable(g_00000001416BA558)
{
    sub_0000000140D13290(this);
}
