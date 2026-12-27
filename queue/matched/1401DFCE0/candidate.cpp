// Whether a widget's unit takes the item that the player holds: a monster does only while nothing is held.
struct Unit
{
    int nType;                              // 0x00
};
extern void* g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object, seen through the types this unit names
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
// 0x0000000140133DC0
static __declspec(noinline) void* sub_0000000140133DC0()
{
    return g_0000000141DEBBA0;
}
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
struct ItemWidget_1401DFCE0
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8

    Unit* GetUnit() const { return nUnitId == -1 && nUnitType == 6 ? nullptr : CLIENT_FindUnit(nUnitId, nUnitType); }
};

// 0x00000001401DFCE0
bool sub_00000001401DFCE0(const ItemWidget_1401DFCE0* pWidget)
{
    bool bResult = true;
    void* const pHeld = sub_0000000140133DC0();
    const Unit* pUnit = pWidget->GetUnit();
    if (pUnit && pUnit->nType == 1 && pHeld)
        bResult = false;
    return bResult;
}
