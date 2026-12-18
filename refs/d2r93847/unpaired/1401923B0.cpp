// 0x00000001401923B0  auto gold pickup
// D2R-only (auto gold pickup): whether a unit passes the pickup filter for an interaction type: type 43 skips items
// 0x14033F170 rejects; type 90 needs the unit in a room and 0x14033E890's approval; any other type passes. The
// object in rcx is not used.

struct D2UnitStrc;
struct D2ActiveRoomStrc;

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
bool sub_000000014033E890(D2UnitStrc* pUnit);   // 0x000000014033E890
bool sub_000000014033F170(D2UnitStrc* pUnit);   // 0x000000014033F170

// 0x00000001401923B0
bool sub_00000001401923B0(void* pUnused, D2UnitStrc* pUnit, int nType)
{
    switch (nType)
    {
    case 90:
        if (!UNITS_GetRoom(pUnit) || !sub_000000014033E890(pUnit))
        {
            return false;
        }
        return true;

    case 43:
        if (UNITS_GetUnitType(pUnit) == 4 && !sub_000000014033F170(pUnit))
        {
            return false;
        }
        break;
    }

    return true;
}
