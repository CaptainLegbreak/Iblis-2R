// Changes a monster into another type if that type allows it, keeping its champion and unique state.
struct Game { char pad[0x106]; unsigned char version; };
struct MonsterData { char pad[0x1a]; unsigned char flags; };
struct Unit { int type, id, guid; char pC[4]; MonsterData* data; };
struct D2ActiveRoomStrc; struct D2UnitStrc;
struct Record_14006CAE0 { char aData[0x1fc]; };
struct ChangeArgs { unsigned short flags, pad2; unsigned pad4; void* extra; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char, int); // 0x000000014006CAE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_00000001403AAC60(Game*, Unit*); // 0x00000001403AAC60
void sub_00000001403AA350(Game*, D2ActiveRoomStrc*, Unit*, int, ChangeArgs*); // 0x00000001403AA350
void UNITS_ChangeAnimMode(D2UnitStrc*, int); // 0x000000014027F320
inline MonsterData* GetMonsterData(Unit* u) { if (u && u->type == 1) return u->data; return nullptr; }
inline bool HasMonsterFlag(Unit* u, int m) { MonsterData* p = GetMonsterData(u); return p && (p->flags & m); }

// 0x00000001403AB4E0
int sub_00000001403AB4E0(Game* game, Unit* unit, int id, int mode)
{
    if (!unit || unit->type != 1)
        return 0;
    Record_14006CAE0* record = sub_000000014006CAE0(game->version, id);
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
    sub_00000001403AAC60(game, unit);
    unit->id = id;
    sub_00000001403AA350(game, room, unit, guid, &args);
    UNITS_ChangeAnimMode((D2UnitStrc*)unit, mode);
    return 1;
}
