struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags); // 0x0000000140492CF0
D2UnitStrc* sub_0000000140492D60(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pSpawnData, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags); // 0x0000000140492D60
void sub_000000014049EDB0(D2GameStrc* pGame, D2UnitStrc* pMonster); // 0x000000014049EDB0
int sub_0000000140509CC0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pSpawnData, int nMonsterId, int* pX, int* pY, int nPlacementArg); // 0x0000000140509CC0

// 0x000000014049E980
D2UnitStrc* MONSTERUNIQUE_SpawnUniqueMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pSpawnData, int nX, int nY, int nMonsterId, int nPlacementArg, short nFlags)
{
    if (!nX && !nY)
    {
        if (!sub_0000000140509CC0(pGame, pRoom, pSpawnData, nMonsterId, &nX, &nY, nPlacementArg))
            return nullptr;
    }

    const short nSpawnFlags = nFlags | 0x140;
    D2UnitStrc* pMonster;
    if (pSpawnData)
        pMonster = sub_0000000140492D60(pGame, pRoom, pSpawnData, nX, nY, nMonsterId, 1, -1, nSpawnFlags);
    else
    {
        pMonster = SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, 1, -1, nSpawnFlags);
        if (!pMonster)
            pMonster = SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, 1, 5, nSpawnFlags);
    }
    if (pMonster)
        sub_000000014049EDB0(pGame, pMonster);
    return pMonster;
}
