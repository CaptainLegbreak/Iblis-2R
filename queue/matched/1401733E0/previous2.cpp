struct Unit {
    int type;
    int classId;
};
struct Selection {
    int reserved;
    int id;
};
struct ClassPanel {
    unsigned char reserved[8];
    struct Entry { unsigned char reserved[28]; int classId; } *entry;
};
extern int g_PlayerIndex; // 0x141EBE5EC
extern ClassPanel* g_0000000141EDAEB0; // 0x141EDAEB0
Unit* sub_0000000140073B10(int); // 0x140073B10
void* sub_0000000140172100(); // 0x140172100
void sub_0000000140173280(int id, bool b);   // 0x0000000140173280

// 0x1401733E0
bool sub_00000001401733E0()
{
    Unit* player = sub_0000000140073B10(g_PlayerIndex);
    int id = -1;
    if (player)
        id = player->classId;
    Selection* selection = static_cast<Selection*>(sub_0000000140172100());
    if (selection) {
        switch (selection->id) {
        case 513:
            if (id == 4) {
                sub_0000000140173280(id + 11, 0);
                return true;
            }
            break;
        case 514:
            if (id == 2) {
                sub_0000000140173280(id + 9, 0);
                return true;
            }
            break;
        case 515:
            if (id == 3) {
                sub_0000000140173280(10, 0);
                return true;
            }
            break;
        }
    }
    sub_0000000140173280(id == g_0000000141EDAEB0->entry->classId, 0);
    return true;
}
