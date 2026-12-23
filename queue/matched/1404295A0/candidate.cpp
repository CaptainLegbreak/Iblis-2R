struct Game;
struct Quest {
    unsigned char reserved[20];
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[287];
    bool timerActive;
};
void VisitPlayer(); // 0x140428780
struct Owner_140367870;
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
void IteratePlayers(Owner_140367870* pOwner, int nState, void* pArg, UnitCallback_140378CE0 pfnCallback, char nIterate);   // 0x0000000140367870

// 0x1404295A0
bool sub_00000001404295A0(Game*, Quest* quest)
{
    if (quest->state == 5) {
        quest->flags = 0;
        IteratePlayers((Owner_140367870*)quest, 13, 0, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer), true);
    }
    quest->timerActive = false;
    return true;
}
