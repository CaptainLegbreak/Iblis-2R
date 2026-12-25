struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
extern void* g_0000000141DEBD48;   // 0x0000000141DEBD48
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
struct IdObjectMap_1400DD120;
// non-original: an unread argument that the image still stores.
struct Unread_14014ED20
{
    unsigned long long n;
};
void sub_000000014014ED20(IdObjectMap_1400DD120& tMap, Unread_14014ED20 tUnread, const void* pSource);   // 0x000000014014ED20
void sub_0000000140143DA0();   // 0x0000000140143DA0
void sub_0000000140115DC0(Unit* pUnit, unsigned short nMenu, void (*pfnCallback)());   // 0x0000000140115DC0

// The monster the player is talking to.
inline Unit* GetNpc_140144990()
{
    return g_0000000141DEBCF0 ? CLIENT_FindUnit(g_0000000141DEBCEC, 1) : nullptr;
}

// Opens the NPC's menu (text 0x152) and clears the state of the one before it.
// 0x0000000140144990
bool sub_0000000140144990(void* pUnused)
{
    if (GetNpc_140144990())
    {
        sub_0000000140115DC0(GetNpc_140144990(), 0x152, sub_0000000140143DA0);
        g_0000000141DEBC30 = true;
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(*reinterpret_cast<IdObjectMap_1400DD120*>(g_0000000141E076B0), {}, &nValue);
        g_0000000141DEBD48 = nullptr;
    }
    return true;
}
