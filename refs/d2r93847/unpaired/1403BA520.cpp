// Missile.cpp: for a missile record of kind 2, true when there is no target unit, or its room exists and is in
// town (0x1402F0750); false otherwise.

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct sub_00000001403BA520_Record
{
    char _unk0x00[0x8];
    unsigned char nKind;                             // +0x08
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750

// 0x00000001403BA520
bool sub_00000001403BA520(sub_00000001403BA520_Record* pRecord, D2UnitStrc* pUnit)
{
    if (pRecord->nKind == 2)
    {
        if (!pUnit)
        {
            return true;
        }

        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (!pRoom || sub_00000001402F0750(pRoom))
        {
            return true;
        }
    }

    return false;
}
