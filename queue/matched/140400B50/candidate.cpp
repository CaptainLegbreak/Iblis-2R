// Full ordinary missile damage callback source: Codex MissMode.cpp, anchored table14164DDA0.
struct Game
{
    char p[0x106];
    unsigned char tableIndex;
};
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct Record_1400DD730;
struct Record_14006CAE0;
struct Linked_14006CB50;
struct Unit
{
    int type, classId;
    char p8[0x28 - 8];
    unsigned low, high;
    char p30[0x88 - 0x30];
    StatList* stats;
    char p90[0xE8 - 0x90];
    int ownerType, ownerId;
    char pF0[0x128 - 0xF0];
    unsigned secondaryFlags;
    char p12C[0x1BD - 0x12C];
    unsigned char tableIndex;
};
struct Damage
{
    unsigned hitClass;
    unsigned short resultFlags;
    char p6[0x18 - 6];
    int physical;
};
struct MissileRecord
{
    char p[0x9C];
    int param0, param1;
};
Record_1400DD730* sub_00000001400DD730(unsigned char, int); // 0x1400DD730
Record_14006CAE0* sub_000000014006CAE0(unsigned char, int); // 0x14006CAE0
Linked_14006CB50* sub_000000014006CB50(unsigned char, int); // 0x14006CB50
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int GetTotal(StatList*, int, StatRecord*);      // 0x140250F10
struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc*, int, int); // 0x1403772D0
struct D2DamageStrc;
void DamageValue(Game* p0, Unit* p1, Unit* p2, D2DamageStrc* p3);   // 0x1403F07E0
void AddDamage(Game*, Unit*, void*, Damage*, int);       // 0x1403F0E40
// Non-original bounded record projections preserve actual returned record extents and bytes.
inline unsigned ClassId(Unit* u)
{
    if (!u)
        return ~0u;
    return u->classId;
}
inline MissileRecord* Record(Game* g, Unit* u)
{
    return reinterpret_cast<MissileRecord*>(sub_00000001400DD730(g->tableIndex, (int)ClassId(u)));
}
inline bool Undead(Unit* u)
{
    if (!u || u->type != 1)
        return false;
    auto r = reinterpret_cast<unsigned char*>(sub_000000014006CAE0(u->tableIndex, u->classId));
    return r && ((r[0x3D] & 8) || (r[0x3D] & 0x10));
}
inline bool Demon(Unit* u)
{
    if (!u || u->type != 1)
        return false;
    auto r = reinterpret_cast<unsigned char*>(sub_000000014006CAE0(u->tableIndex, u->classId));
    return r && (r[0x3D] & 0x20);
}
inline int Ratio(int value, int multiplier, int divisor)
{
    if (!divisor)
        return 0;
    if (value > 0x100000)
    {
        if (divisor <= (value >> 4))
            return multiplier * (value / divisor);
        return (int)(value * (long long)multiplier / divisor);
    }
    if (multiplier > 0x10000)
    {
        if (divisor > (multiplier >> 4))
            return (int)(value * (long long)multiplier / divisor);
        return value * (multiplier / divisor);
    }
    return multiplier * value / divisor;
}
inline Unit* Owner(Game* g, Unit* u)
{
    if (!u || !(u->secondaryFlags & 0x400))
        return nullptr;
    return reinterpret_cast<Unit*>(sub_00000001403772D0(reinterpret_cast<D2GameStrc*>(g), u->ownerType, u->ownerId));
}
inline int Total(Unit* u, int stat)
{
    auto s = u->stats;
    if (!s)
        return 0;
    auto r = sub_00000001400F94C0(u->tableIndex, stat);
    if (!r)
        return 0;
    return GetTotal(s, stat << 16, reinterpret_cast<StatRecord*>(r));
}
template <int flag>
inline int MonFlag(Game* g, Unit* u)
{
    auto r = reinterpret_cast<unsigned char*>(sub_000000014006CB50(g->tableIndex, u->classId));
    return (!r) ? 0 : r[4 + (flag >> 3)] & (1 << (flag & 7));
}
inline unsigned Random(Unit* u)
{
    unsigned long long seed = (unsigned long long)u->low * 0x6AC690C5 + u->high;
    u->low = (unsigned)seed;
    u->high = (unsigned)(seed >> 32);
    return (unsigned)seed;
}
// Non-original source boundary computes the same chance, zero on all source early-exit paths.
inline int Chance(Game* g, Unit* u, MissileRecord* r)
{
    if (u->type == 0)
    {
        if (r->param0 < 1)
            return 0;
        return r->param1;
    }
    if (u->type != 1)
        return 0;
    int param = r->param0;
    if (param < 1)
    {
        if (!MonFlag<10>(g, u))
            return 0;
        return r->param1;
    }
    if (param == 1)
    {
        if (MonFlag<10>(g, u))
            return 2 * r->param1;
        if (!MonFlag<11>(g, u))
            return r->param1;
        return 0;
    }
    if (param > 1)
    {
        if (MonFlag<10>(g, u))
            return 3 * r->param1;
        if (!MonFlag<11>(g, u))
            return 2 * r->param1;
        return r->param1;
    }
    return 0;
}
// 0x140400B50
void MoltenBoulder(Game* g, Unit* m, Unit* u, Damage* d)
{
    if (!m || m->type != 3)
        return;
    auto r = Record(g, m);
    if (!r || !u)
        return;
    int chance = Chance(g, u, r);
    if (chance > 0 && (int)(Random(m) % 100) < chance)
        d->resultFlags |= 8;
}
