// Changes a monster into another type if that type allows it, keeping its champion and unique state.
struct Game { char pad[0x106]; unsigned char version; };
struct MonsterData { char pad[0x1a]; unsigned char flags; };
struct Unit { int type, id, guid; char pC[4]; MonsterData* data; };
struct D2ActiveRoomStrc; struct D2UnitStrc;
struct Record_1400670E0 { char aData[0x1fc]; };
struct ChangeArgs { unsigned short flags, pad2; unsigned pad4; void* extra; };
Record_1400670E0* sub_00000001400670E0(unsigned char, int); // 0x00000001400670E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
void sub_000000014035EEC0(Game*, Unit*); // 0x000000014035EEC0
void sub_000000014035E5D0(Game*, D2ActiveRoomStrc*, Unit*, int, ChangeArgs*); // 0x000000014035E5D0
void UNITS_ChangeAnimMode(D2UnitStrc*, int); // 0x0000000140238380
inline MonsterData* GetMonsterData(Unit* u) { if (u && u->type == 1) return u->data; return nullptr; }
inline bool HasMonsterFlag(Unit* u, int m) { MonsterData* p = GetMonsterData(u); return p && (p->flags & m); }

// 0x000000014035F7D0
int sub_000000014035F7D0(Game* game, Unit* unit, int id, int mode)
{
    if (!unit || unit->type != 1)
        return 0;
    Record_1400670E0* record = sub_00000001400670E0(game->version, id);
    if (!record || !(record->aData[0x3f] & 2))
        return 0;
    D2ActiveRoomStrc* room = UNITS_GetRoom((D2UnitStrc*)unit);
    int guid = unit->guid;
    ChangeArgs args;
    args.flags = 0;
    args.extra = nullptr;
    if (HasMonsterFlag(unit, 15))
        args.flags |= 0x100;
    if (HasMonsterFlag(unit, 16))
        args.flags |= 0x200;
    sub_000000014035EEC0(game, unit);
    unit->id = id;
    sub_000000014035E5D0(game, room, unit, guid, &args);
    UNITS_ChangeAnimMode((D2UnitStrc*)unit, mode);
    return 1;
}
