// 0x00000001404926B0  Source/D2Game/Unit/SUnit.cpp
// Based on Iblis-Codex SUNIT_SpawnPresetUnit (Source/D2Game/UNIT/SUnit.cpp): creates a room's preset unit at its
// position; a monster takes over the preset's map AI, an object runs the quests' preset hook. D2R's create call takes
// one more (16-bit) argument, 0x10 for monsters.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2MapAIStrc;

struct D2DrlgCoordsStrc
{
    int nSubtileX;                                   // +0x00
    int nSubtileY;                                   // +0x04
    int nSubtileWidth;                               // +0x08
    int nSubtileHeight;                              // +0x0C
    int nTileXPos;                                   // +0x10
    int nTileYPos;                                   // +0x14
    int nTileWidth;                                  // +0x18
    int nTileHeight;                                 // +0x1C
};

struct D2PresetUnitStrc
{
    int nMode;                                       // +0x00
    int nIndex;                                      // +0x04
    int nXpos;                                       // +0x08
    char _unk0x0C[0xC];
    D2MapAIStrc* pMapAI;                             // +0x18
    int nUnitType;                                   // +0x20
    int nYpos;                                       // +0x24
};

void sub_00000001402EFB40(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords);   // 0x00000001402EFB40
D2UnitStrc* sub_000000014048DC50(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nUnitType, int nClassId, int nX, int nY, int nMode, int nUnitFlags, short nFlags);   // 0x000000014048DC50
D2MapAIStrc** AIGENERAL_GetMapAiFromUnit(D2UnitStrc* pUnit);   // 0x00000001404A5AF0
void sub_00000001403DBB40(D2MapAIStrc** ppPresetMapAI, D2MapAIStrc** ppMapAI);   // 0x00000001403DBB40
void sub_0000000140513D30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MapAIStrc* pMapAI);   // 0x0000000140513D30

// 0x00000001404926B0
void SUNIT_SpawnPresetUnit(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2PresetUnitStrc* pPresetUnit)
{
    D2DrlgCoordsStrc pCoord;

    sub_00000001402EFB40(pRoom, &pCoord);

    const int nX = pPresetUnit->nXpos + pCoord.nSubtileX;
    const int nY = pPresetUnit->nYpos + pCoord.nSubtileY;
    D2UnitStrc* pUnit = sub_000000014048DC50(pGame, pRoom, pPresetUnit->nUnitType, pPresetUnit->nIndex, nX, nY, pPresetUnit->nMode, 0, pPresetUnit->nUnitType != 1 ? 0 : 0x10);
    if (!pUnit)
    {
        return;
    }

    if (pPresetUnit->nUnitType == 1)
    {
        D2MapAIStrc** ppPresetMapAI = &pPresetUnit->pMapAI;
        D2MapAIStrc** ppMapAI = AIGENERAL_GetMapAiFromUnit(pUnit);
        if (*ppPresetMapAI)
        {
            sub_00000001403DBB40(ppPresetMapAI, ppMapAI);
        }
    }
    else if (pPresetUnit->nUnitType == 2)
    {
        sub_0000000140513D30(pGame, pUnit, pPresetUnit->pMapAI);
    }
}
