// Complete SkillDesc_004E1FF0.cpp1248, validatedClientDo7.
struct Unit
{
    char prefix[0x124];
    unsigned flags;
    char gap128[4];
    int nTargetIndex;
    char gap130[0x8D];
    unsigned char tableIndex;
};
struct Unit_140076480;
struct Room_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480*); // 0x140076480
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char, int); // 0x14006CD90
int sub_0000000140200DF0(Unit*, int);                       // 0x140200DF0
struct D2UnitStrc;
D2UnitStrc* sub_00000001401B7910(D2UnitStrc* p0, int p1, int p2, int p3, int p4);   // 0x1401B7910
// Full primary CreateMissileToTarget role, modern fifth actual nTargetIndex fromUnit12C/-1 retained; helper opaque.
inline unsigned char Version(Unit* u)
{
    if (!u)
        return 0;
    return u->tableIndex;
}
// 0x1402019F0
int sub_00000001402019F0(Unit* u, int id, int level)
{
    if (!sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)))
        return 0;
    if (!sub_000000014006CD90(Version(u), id))
        return 0;
    int missile = sub_0000000140200DF0(u, id);
    if (missile < 0)
        return 0;
    if (u <= 0)
    {
        sub_00000001401B7910((D2UnitStrc*)u, missile, id, level, -1);
        return 1;
    }
    sub_00000001401B7910((D2UnitStrc*)u, missile, id, level, u->nTargetIndex);
    u->flags |= 0x40;
    return 1;
}
