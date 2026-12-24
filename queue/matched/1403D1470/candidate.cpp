struct Unit {
    int type;
    int classId;
    int id;
};
struct QuestNpcFilter {
    unsigned char reserved[84];
    int playerIds[12];
    unsigned short playerCount;
};

// 0x1403D1470
bool sub_00000001403D1470(QuestNpcFilter* quest, short npc, Unit* player)
{
    int id = !player ? -1 : player->id;
    for (int i = 0; i < quest->playerCount; ++i) {
        if (quest->playerIds[i] == id) {
            if (npc == 147 || npc == 155)
                return false;
            return true;
        }
    }
    return false;
}
