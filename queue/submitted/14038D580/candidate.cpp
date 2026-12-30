#define OR ||
#define AND &&
struct D2GameStrc;
struct D2UnitStrc;
struct D2LevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char pad00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char sub_0000000140236B10(D2UnitStrc* pUnit);   // 0x0000000140236B10
int sub_000000014038EF40(D2GameStrc* pGame, D2UnitStrc* pObject);   // 0x000000014038EF40

typedef int (*ShrineFunc)(D2GameStrc* pGame, D2UnitStrc* pObject);
extern ShrineFunc const g_1415737A0[10];   // 0x00000001415737A0
// iblis: differs the handlers take the game and the object: the only call sites, here, set both rcx and rdx, and the table is read-only data

static __forceinline int GetRoomLevel(D2ActiveRoomStrc* pRoom) { return !pRoom ? 0 : pRoom->data->pLevel->nLevelId; }

// Runs the handler for an object's stored type. A few types fall back to a common handler on some levels.
// 0x000000014038D580
void sub_000000014038D580(D2GameStrc* pGame, D2UnitStrc* pObject)
{
    const int nLevel = GetRoomLevel(UNITS_GetRoom(pObject));
    unsigned char nType = sub_0000000140236B10(pObject);
    nType &= 0x7F;
    if (nType >= 10)
        return;
    if (nType == 8)
    {
        if (nLevel >= 75)
        {
            sub_000000014038EF40(pGame, pObject);
            return;
        }
    }
    else if (nType == 3)
    {
        if (nLevel < 40 AND nLevel != 25)
        {
            sub_000000014038EF40(pGame, pObject);
            return;
        }
    }
    else if (nType == 1 OR nType == 4)
    {
        if (nLevel < 40)
        {
            sub_000000014038EF40(pGame, pObject);
            return;
        }
    }
    g_1415737A0[nType](pGame, pObject);
}
