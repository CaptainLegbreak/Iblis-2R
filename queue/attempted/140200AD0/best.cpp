// 0x0000000140200AD0  both units outside town and the pair passes 0x140076D10

struct D2DrlgLevelStrc
{
    unsigned char _unk00[0x1F8];
    int nLevelId;
};

struct D2DrlgRoomStrc
{
    unsigned char _unk00[0x90];
    D2DrlgLevelStrc* pLevel;
};

struct D2ActiveRoomStrc
{
    unsigned char _unk00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;
};

struct D2UnitStrc
{
    int dwUnitType;
};

D2UnitStrc* sub_0000000140076480(D2UnitStrc*);   // 0x0000000140076480
int sub_0000000140076D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x0000000140076D10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

// Inlined from DrlgDrlg.cpp by LTCG.
inline int DRLG_GetLevelId(D2DrlgLevelStrc* pLevel)
{
    return pLevel->nLevelId;
}

// Inlined from DrlgRoom.cpp by LTCG.
inline int DRLGROOM_GetLevelId(D2DrlgRoomStrc* pDrlgRoom)
{
    return DRLG_GetLevelId(pDrlgRoom->pLevel);
}

// Inlined from Dungeon.cpp by LTCG.
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (DRLGROOM_GetLevelId(pRoom->pDrlgRoom))
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        }
    }
    return 0;
}

static __forceinline int UNITS_IsInTown(D2UnitStrc* const& pUnit)
{
    return DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit));
}

// 0x0000000140200AD0
int sub_0000000140200AD0(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = sub_0000000140076480(pUnit);
    if (pTarget && !UNITS_IsInTown(pUnit) && !UNITS_IsInTown(pTarget))
    {
        switch (pTarget->dwUnitType)
        {
        case 0:
        case 1:
            if (sub_0000000140076D10(pUnit, pTarget, -1))
                return 1;
        }
    }
    return 0;
}
