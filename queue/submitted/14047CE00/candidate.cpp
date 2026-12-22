extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Full ordinary SkillMonst.cpp2783 FetishAura + Skills.cpp1240/1259/3570 inline helper bodies. Source table14164C9F0 slot111.
struct Game
{
    char p[0x106];
    unsigned char tableIndex;
};
struct Unit
{
    int type, classId;
    char p8[0x124 - 8];
    unsigned flags;
    char p128[0x1BD - 0x128];
    unsigned char tableIndex;
};
struct SkillRecord
{
    char p[0x1B8];
    int param0, param1, param2, param3;
};
struct Search
{
    Unit** data;
    unsigned long long count;
    long long capacity;
};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char p0, int p1);   // 0x14006CD90
int TargetXY(Game*, Unit*, int*, int*);           // 0x1403B4750
Search* AllocSearch(Game*, Unit*, int, int, int); // 0x1403AEB70
int Hostile(Game* p0, Unit* p1, Unit* p2, bool p3);   // 0x140379B10
int CanApply(Game*, Unit*, Unit*);                // 0x14045A950
struct Event_1403EACC0;
void ApplyState(Event_1403EACC0*); // 0x1403AEF40
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
struct Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
extern char g_0000000141D0B100[];  // 0x141D0B100
// Non-original ordinary constructor boundary initializes every real48B field; no extra storage or uses.
struct Curse
{
    Unit* caster;
    Unit* target;
    int skill, level, duration, stat, value, state;
    void* remove;
};
inline unsigned char Version(Unit* u)
{
    if (!u)
        return 0;
    return u->tableIndex;
}
// Non-original explicit publication phase uses only the actual initialized48B fields, preserving the source parameter expressions.
inline void ApplyParams(Unit* u, Unit* target, int skill, int level)
{
    auto r = reinterpret_cast<SkillRecord*>(((void*)sub_000000014006CD90(Version(u), skill)));
    Curse c;
    c.duration = level;
    c.caster = u;
    c.target = target;
    c.skill = skill;
    c.duration *= r->param1;
    c.level = level;
    c.stat = 68;
    c.state = 25;
    c.remove = nullptr;
    _ReadWriteBarrier();   // non-original: keeps the stores around it apart
    c.value = (level - 1) * r->param2 + r->param0;
    ApplyState(reinterpret_cast<Event_1403EACC0*>(&c));
}
// Non-original opaque allocator interface view; actual source UnitFindData owns data unless capacity highbit, then pool-deletes its real object.
inline void FreeSearch(Search* p)
{
    sub_00000001407D0100();
    if (p->capacity >= 0)
    {
        auto data = p->data;
        ((Allocator*)sub_0000000140BB4BD0())->Free(data);
        p->data = nullptr;
    }
    reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(p);
}
// 0x14047CE00
int FetishAura(Game* g, Unit* u, int skill, int level)
{
    int x, y;
    if (!TargetXY(g, u, &x, &y))
        return 0;
    if (u)
        u->flags |= 0x40;
    auto r = reinterpret_cast<SkillRecord*>(((void*)sub_000000014006CD90(g->tableIndex, skill)));
    int size = r->param3 + 2 * level;
    auto search = AllocSearch(g, u, size, x, y);
    auto end = search->data + search->count;
    for (auto it = search->data; it != end; ++it)
    {
        auto target = *it;
        if (!Hostile(g, u, target, (bool)1) && target)
        {
            switch ((unsigned)target->classId)
            {
            case 141:
            case 142:
            case 143:
            case 144:
            case 145:
            case 396:
            case 397:
            case 398:
            case 399:
            case 400:
                if (CanApply(g, u, target))
                    ApplyParams(u, target, skill, level);
                break;
            }
        }
    }
    FreeSearch(search);
    return 1;
}
