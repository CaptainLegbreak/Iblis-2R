struct D2GameStrc;
struct Quest {
    void* callbacks;
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[4];
    bool timerActive;
    bool started;
    bool pending;
};
void VisitPlayer(); // 0x1403B4150
struct D2UnitStrc;
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0

bool CanStart(Quest*); // 0x1403B3F30

// 0x1403B3DC0
bool sub_00000001403B3DC0(D2GameStrc*, Quest* quest)
{
    quest->timerActive = false;
    if (!quest->started) {
        if (!CanStart(quest)) {
            quest->pending = true;
            return true;
        }
        volatile Quest* current = quest;
        current->started = true;
        SUNIT_IterateUnitsOfType(current->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
    return true;
}
