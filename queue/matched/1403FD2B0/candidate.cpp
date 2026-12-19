// Full primary MissMode.cpp1199 +verified93847unpaired4600D0, anchored srvhit32.
struct D2GameStrc{char p0[0x106];unsigned char version;};
struct ObjectData{char p0[0x30];unsigned char triggered;};
struct D2UnitStrc{int type;unsigned classId;char p8[8];ObjectData*data;};
struct Record{char p0[0x68];int level;};
struct Record_1400DD730;
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
void sub_00000001403F3F50(D2GameStrc*,D2UnitStrc*,int); // 0x1403F3F50
// Actual nullable trigger projection from newly exact3F3F50, not an invented data value.
inline unsigned char* Trigger(D2UnitStrc*u){if(!u||u->type!=3||!u->data)return nullptr;return &u->data->triggered;}
// non-original unsigned lowDWORD accessor preserves the real32-bit class id and nullUINT_MAX; conversion to the signed lookup index preserves its bits on the pinnedMSVC ABI.
inline unsigned ClassId(D2UnitStrc*u){if(!u)return~0u;return u->classId;}
inline unsigned char Triggered(D2UnitStrc*u){auto p=Trigger(u);if(p)return*p;return 0;}
// 0x00000001403FD2B0
int MISSMODE_SrvHit32_CairnStones(D2GameStrc* game, D2UnitStrc* missile, D2UnitStrc* target)
{
    const Record* record = reinterpret_cast<const Record*>(
        sub_00000001400DD730(game->version, static_cast<int>(ClassId(missile))));
    if (record && !target && !Triggered(missile))
        sub_00000001403F3F50(game, missile, record->level);
    return 0;
}
