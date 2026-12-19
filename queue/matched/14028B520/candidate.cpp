// One slot of the table: an empty list and a count that starts at 1.
struct TableSlot_14028B520
{
    void* pHead;            // 0x00
    void* pTail;            // 0x08
    long long nCount;       // 0x10
    long long nReserved;    // 0x18
};

struct TableTail_14028B520
{
    void* pHead;            // 0x00
    void* pTail;            // 0x08
    long long nCount;       // 0x10
};

struct __declspec(align(16)) Table_14028B520
{
    bool bEnabled;                      // 0x000
    void* pOwner;                       // 0x008
    TableSlot_14028B520 aSlots[46];     // 0x010
    TableTail_14028B520 tTail;          // 0x5D0
};

extern Table_14028B520 g_0000000141F8D230;   // 0x0000000141F8D230
// iblis: differs the atexit unit only passes its address; this unit writes its members

inline void ResetSlot(TableSlot_14028B520& tSlot)
{
    tSlot.pHead = nullptr;
    tSlot.pTail = nullptr;
    tSlot.nCount = 1;
    tSlot.nReserved = 0;
}

// Constructs the table: enabled, no owner, and every slot an empty list with a count of 1.
// 0x000000014028B520
Table_14028B520* sub_000000014028B520()
{
    g_0000000141F8D230.bEnabled = true;
    g_0000000141F8D230.pOwner = nullptr;
    ResetSlot(g_0000000141F8D230.aSlots[0]);
    ResetSlot(g_0000000141F8D230.aSlots[1]);
    ResetSlot(g_0000000141F8D230.aSlots[2]);
    ResetSlot(g_0000000141F8D230.aSlots[3]);
    ResetSlot(g_0000000141F8D230.aSlots[4]);
    ResetSlot(g_0000000141F8D230.aSlots[5]);
    ResetSlot(g_0000000141F8D230.aSlots[6]);
    ResetSlot(g_0000000141F8D230.aSlots[7]);
    ResetSlot(g_0000000141F8D230.aSlots[8]);
    ResetSlot(g_0000000141F8D230.aSlots[9]);
    ResetSlot(g_0000000141F8D230.aSlots[10]);
    ResetSlot(g_0000000141F8D230.aSlots[11]);
    ResetSlot(g_0000000141F8D230.aSlots[12]);
    ResetSlot(g_0000000141F8D230.aSlots[13]);
    ResetSlot(g_0000000141F8D230.aSlots[14]);
    ResetSlot(g_0000000141F8D230.aSlots[15]);
    ResetSlot(g_0000000141F8D230.aSlots[16]);
    ResetSlot(g_0000000141F8D230.aSlots[17]);
    ResetSlot(g_0000000141F8D230.aSlots[18]);
    ResetSlot(g_0000000141F8D230.aSlots[19]);
    ResetSlot(g_0000000141F8D230.aSlots[20]);
    ResetSlot(g_0000000141F8D230.aSlots[21]);
    ResetSlot(g_0000000141F8D230.aSlots[22]);
    ResetSlot(g_0000000141F8D230.aSlots[23]);
    ResetSlot(g_0000000141F8D230.aSlots[24]);
    ResetSlot(g_0000000141F8D230.aSlots[25]);
    ResetSlot(g_0000000141F8D230.aSlots[26]);
    ResetSlot(g_0000000141F8D230.aSlots[27]);
    ResetSlot(g_0000000141F8D230.aSlots[28]);
    ResetSlot(g_0000000141F8D230.aSlots[29]);
    ResetSlot(g_0000000141F8D230.aSlots[30]);
    ResetSlot(g_0000000141F8D230.aSlots[31]);
    ResetSlot(g_0000000141F8D230.aSlots[32]);
    ResetSlot(g_0000000141F8D230.aSlots[33]);
    ResetSlot(g_0000000141F8D230.aSlots[34]);
    ResetSlot(g_0000000141F8D230.aSlots[35]);
    ResetSlot(g_0000000141F8D230.aSlots[36]);
    ResetSlot(g_0000000141F8D230.aSlots[37]);
    ResetSlot(g_0000000141F8D230.aSlots[38]);
    ResetSlot(g_0000000141F8D230.aSlots[39]);
    ResetSlot(g_0000000141F8D230.aSlots[40]);
    ResetSlot(g_0000000141F8D230.aSlots[41]);
    ResetSlot(g_0000000141F8D230.aSlots[42]);
    ResetSlot(g_0000000141F8D230.aSlots[43]);
    ResetSlot(g_0000000141F8D230.aSlots[44]);
    ResetSlot(g_0000000141F8D230.aSlots[45]);
    g_0000000141F8D230.tTail.pHead = nullptr;
    g_0000000141F8D230.tTail.pTail = nullptr;
    g_0000000141F8D230.tTail.nCount = 1;
    return &g_0000000141F8D230;
}
