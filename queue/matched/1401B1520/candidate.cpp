struct Unit;
struct Inventory {
    unsigned int signature;
    unsigned char reserved[60];
    Unit* cursor;
};
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void* GetPlayerData(Unit*); // 0x140236970

struct Widget;
struct Panel {
    unsigned char reserved[1088];
    Widget* widget;
};
extern int g_0000000141DEBE64; // 0x141DEBE64
extern int g_0000000141DEBE6C; // 0x141DEBE6C
Panel* sub_0000000140156960(); // 0x140156960
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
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

// 0x1401B1520
void sub_00000001401B1520()
{
    Panel* panel = sub_0000000140156960();
    if (!panel)
        return;
    Widget* widget = panel->widget;
    if (!widget)
        return;
    sub_00000001406016E0((Handler_1406016E0*)widget, 0);
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    Inventory* inventory = player ? static_cast<Inventory*>(GetPlayerData(player)) : nullptr;
    if (inventory && inventory->signature == 0x01020304 && inventory->cursor) {
        if (g_0000000141DEBE64 != 2 || !CLIENT_FindUnit(g_0000000141DEBE6C, 4))
            return;
    }
    sub_00000001406016E0((Handler_1406016E0*)widget, 1);
}
