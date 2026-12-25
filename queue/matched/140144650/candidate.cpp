struct Unit {
    int type;
    int classId;
};
struct Selection {
    int reserved;
    int id;
};
struct G {
    unsigned char reserved[8];
    struct Entry { unsigned char reserved[28]; int classId; } *entry;
};
extern int g_PlayerIndex; // 0x141DD2314
extern G* g_0000000141DEBC40; // 0x141DEBC40
Unit* sub_000000014006B290(int); // 0x14006B290
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
void sub_00000001401444A0(int id, bool b);   // 0x00000001401444A0

// 0x140144650
bool sub_0000000140144650()
{
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    int id = -1;
    if (player)
        id = player->classId;
    Selection* selection = g_0000000141DEBCF0 ? reinterpret_cast<Selection*>(GetUnit_140067470(g_0000000141DEBCEC, 1)) : nullptr;
    if (selection) {
        switch (selection->id) {
        case 513:
            if (id == 4) {
                sub_00000001401444A0(id + 11, 0);
                return true;
            }
            break;
        case 514:
            if (id == 2) {
                sub_00000001401444A0(id + 9, 0);
                return true;
            }
            break;
        case 515:
            if (id == 3) {
                sub_00000001401444A0(10, 0);
                return true;
            }
            break;
        }
    }
    sub_00000001401444A0(id == g_0000000141DEBC40->entry->classId, 0);
    return true;
}
