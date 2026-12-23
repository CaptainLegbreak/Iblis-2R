struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct Record{char pad[0xfa];unsigned char usable;};struct ObjectData{Record* record;};struct D2UnitStrc{int type,classId,id,mode;ObjectData* data;unsigned char act;char pad[0x1f];Path* path;};
inline int GetX(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Count{D2UnitStrc* best;char pad[0x18];int range;char pad2[0x14];int health;};
struct Unit;
int sub_0000000140281450(Unit* unit); // 0x140281450
int sub_0000000140256520(D2UnitStrc*,D2UnitStrc*); // 0x140256520
int STATLIST_GetUnitAlignment(D2UnitStrc*); // 0x140255080
// iblis: differs Actual shared unit prefix; canonical Unit struct name from helper source.
int sub_0000000140413030(D2UnitStrc*,int,int); // 0x140413030
// Keeps the living, allied monster in range with the lowest health at or under 75 percent.
// 0x1404AA440
int sub_00000001404AA440(void*, D2UnitStrc* self, D2UnitStrc* unit, Count* result)
{
    if (!unit || unit->type != 1 || unit->mode == 0 || unit->mode == 12)
        return 0;
    if (!sub_0000000140256520(self, unit) || STATLIST_GetUnitAlignment(unit))
        return 0;
    int y = GetY(unit);
    int x = GetX(unit);
    if (sub_0000000140413030(self, x, y) > result->range)
        return 0;
    int health = sub_0000000140281450(reinterpret_cast<Unit*>(unit));
    if (health <= 75 && health != 0 && health < result->health)
    {
        result->best = unit;
        result->health = health;
    }
    return 0;
}
