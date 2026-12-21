struct Unit;
int GetItemCode(Unit*); // 0x000000014026E470
struct StaffQuestData;
struct D2QuestControlStrc
{
    StaffQuestData* pFirst;
};
// non-original: volatile quest-control view retains observed independent lookup snapshots.
struct D2GameStrc
{
    char pad[0x101];
    unsigned char nGameMode;
    char pad2[0x20d6];
    D2QuestControlStrc* volatile pQuestControl;
};
struct StaffQuestData
{
    int id;
    char pad[4];
    D2GameStrc* game;
    char pad2;
    unsigned char active;
    char pad3[0x12];
    unsigned char enabled;
    char pad4[9];
    unsigned char flag;
    char pad5;
    unsigned char changed;
    char pad6[3];
    int result;
    char tail[0x2d8];
    StaffQuestData* next;
};
struct StaffQuestState
{
    int id;
    char pad[4];
    D2GameStrc* game;
    char pad2[0x28];
    int staff, horadric, cube, amulet;
    bool needStaff, needCube;
    char pad3;
    bool done;
};
struct StaffQuestEvent
{
    char pad[0x10];
    Unit* unit;
};
inline StaffQuestData* Find(D2GameStrc* game, int id)
{
    auto control = game->pQuestControl;
    if (!control)
        return nullptr;
    for (auto q = control->pFirst; q; q = q->next)
        if (q->id == id)
            return q;
    return nullptr;
}
inline bool EnabledQuest(D2GameStrc* game)
{
    auto q = Find(game, 10);
    return q && q->enabled;
}
// 0x000000014040B580
void sub_000000014040B580(StaffQuestState* state, StaffQuestEvent* event)
{
    switch (GetItemCode(event->unit))
    {
    case 0x2066736d:
        --state->staff;
        break;
    case 0x20706976:
        --state->amulet;
        break;
    case 0x20747368:
        --state->horadric;
        break;
    case 0x20786f62:
        --state->cube;
        break;
    }
    if (state->done || state->horadric)
        return;
    if (!((state->needCube && state->cube == 0) || (state->amulet == 0 && EnabledQuest(state->game)) ||
          (state->needStaff && state->staff == 0)))
        return;
    auto q = Find(state->game, 13);
    if (q && q->active && q->flag != 1)
    {
        q->result = (q->game->nGameMode != 3) + 8;
        q->changed = 1;
    }
    state->done = true;
}
