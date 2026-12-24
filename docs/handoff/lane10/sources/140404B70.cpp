struct Data { char gap[0x10]; short total; char gap12[2]; float current; int elapsed; char gap1C[0x3C - 0x1C]; int nMode; };
struct Unit { int type, classId; char gap8[4]; int nIndex; Data* data; };
struct D2GameStrc;
struct D2UnitStrc;
int sub_0000000140399200(D2GameStrc*,D2UnitStrc*); // 0x0000000140399200
void sub_0000000140246AF0(void* pUnit, void* pFound);   // 0x0000000140246AF0
void* sub_0000000140397440(D2GameStrc* pGame, Unit* pUnit);   // 0x0000000140397440
int sub_00000001403AA1F0(D2GameStrc* pGame, Unit* pUnit);   // 0x00000001403AA1F0

extern void* g_0000000141733938[];   // 0x0000000141733938
extern void* g_0000000141646528[];   // 0x0000000141646528

struct GameIndex_140404B70
{
    D2GameStrc* pGame;                      // 0x00
    int nIndex;                             // 0x08
};

// Two small callables handed to 0x1402D8A00: the first carries the game and the unit's index, the second the game.
struct IndexCallback_140404B70
{
    const void* pVtbl;                      // 0x00
    GameIndex_140404B70 tBody;              // 0x08
    void* aStorage[2];
    IndexCallback_140404B70(const GameIndex_140404B70& t) : pVtbl(g_0000000141646528), tBody(t) {}
};
struct Callback_140404B70
{
    const void* pVtbl;                      // 0x00
    D2GameStrc* pGame;                      // 0x08
    void* aStorage[3];
    Callback_140404B70(D2GameStrc* p) : pVtbl(g_0000000141733938), pGame(p) {}
};
struct IndexCallback_14012F610;
struct Callback_14012F610;
bool sub_00000001402D8A00(Unit* pUnit, int nValue, const IndexCallback_14012F610& tFirst, const Callback_14012F610& tSecond);   // 0x00000001402D8A00

struct Entry_140404B70
{
    int nValue;
    char pad04[0x0C];
};
extern Entry_140404B70 g_00000001418AA278[];   // 0x00000001418AA278

// The server's missile update: a missile in mode 1 runs its own function, then follows its target if 0x1402D8A00 lets
// it; any other unit takes the ordinary path.
// 0x0000000140404B70
int sub_0000000140404B70(D2GameStrc* pGame, Unit* pUnit)
{
    if (!pUnit || pUnit->type != 3 || !pUnit->data || pUnit->data->nMode != 1)
        return sub_00000001403AA1F0(pGame, pUnit);
    int nResult = sub_0000000140399200(pGame, (D2UnitStrc*)pUnit);
    int nIndex = pUnit->nIndex;
    Callback_140404B70 tSecond(pGame);
    IndexCallback_140404B70 tFirst(GameIndex_140404B70{ pGame, nIndex });
    if (sub_00000001402D8A00(pUnit, g_00000001418AA278[nIndex].nValue, (const IndexCallback_14012F610&)tFirst, (const Callback_14012F610&)tSecond))
    {
        void* pTarget = sub_0000000140397440(pGame, pUnit);
        if (pTarget)
            sub_0000000140246AF0(pUnit, pTarget);
        nResult = 1;
    }
    return nResult;
}
