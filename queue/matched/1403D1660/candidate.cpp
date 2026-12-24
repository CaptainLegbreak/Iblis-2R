struct Game;
struct Quest {
    unsigned char reserved[20];
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[287];
    bool timerActive;
};
void VisitPlayer(); // 0x1403D0700
struct Owner_14031C510;
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
void IteratePlayers(Owner_14031C510* pOwner, int nState, void* pArg, UnitCallback_14032D5F0 pfnCallback, char nIterate);   // 0x000000014031C510

// 0x1403D1660
bool sub_00000001403D1660(Game*, Quest* quest)
{
    if (quest->state == 5) {
        quest->flags = 0;
        IteratePlayers((Owner_14031C510*)quest, 13, 0, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer), true);
    }
    quest->timerActive = false;
    return true;
}
