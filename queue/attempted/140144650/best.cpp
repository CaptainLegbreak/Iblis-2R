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
void* sub_0000000140067470(); // 0x140067470
void sub_00000001401444A0(int id, bool b);   // 0x00000001401444A0

// 0x140144650
bool sub_0000000140144650()
{
    Unit* player = sub_000000014006B290(g_PlayerIndex);
    int id = -1;
    if (player)
        id = player->classId;
    Selection* selection = static_cast<Selection*>(sub_0000000140067470());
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
