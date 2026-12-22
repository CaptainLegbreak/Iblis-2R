#include <cstring>
// Non-original minimal unit/damage prefixes; actual game64-bit seed recurrence from verified4AE670.
struct Seed
{
    unsigned low, high;
};
struct Unit_14042E600
{
    int type, id;
    char p8[0x20];
    Seed seed;
    char p30[0x18d];
    unsigned char tableIndex;
};
struct Record_14006CAE0
{
    char aData[0x1fc];
};
struct Damage
{
    char pad[0x18];
    int a;
    char gap1[4];
    int b;
    char gap2[8];
    int c, d, e, f;
    char gap3[0x108];
    unsigned flags;
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char, int); // 0x000000014006CAE0
void UNITS_SetOverlay(void* p0, int p1);   // 0x0000000140281300
inline unsigned Random(Seed* seed)
{
    unsigned long long value = 0x6ac690c5ull * seed->low + seed->high;
    seed->low = (unsigned)value;
    seed->high = (unsigned)(value >> 32);
    return (unsigned)value;
}
inline int Limited(Seed* seed, const int& maximum)
{
    if (maximum <= 0)
        return 0;
    if ((maximum - 1) & maximum)
        return Random(seed) % static_cast<unsigned>(maximum);
    return Random(seed) & (maximum - 1);
}
// 0x000000014042E600
void sub_000000014042E600(Unit_14042E600* unit, Unit_14042E600* target, Damage* damage)
{
    if (!unit)
        return;
    if (unit->type != 1)
        return;
    auto record = sub_000000014006CAE0(unit->tableIndex, unit->id);
    if (!record || !record->aData[0xf8])
        return;
    int chance = Limited(&unit->seed, 100); /* non-original little-endian low-byte comparison boundary; chance0..99. */
    if (memcmp(&chance, record->aData + 0xf8, 1) >= 0)
        return;
    damage->a *= 2;
    damage->b *= 2;
    damage->c *= 2;
    damage->d *= 2;
    damage->e *= 2;
    damage->f *= 2;
    if (target)
    {
        auto flags = damage->flags;
        if (!(flags & 0xf0))
        {
            damage->flags = flags | 0x10;
            return;
        }
        UNITS_SetOverlay((void*)target, 54);
    }
}
