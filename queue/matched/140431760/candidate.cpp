extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Full ordinary SkillMonst.cpp2783 FetishAura + Skills.cpp1240/1259/3570 inline helper bodies. Source table14164C9F0 slot111.
struct Game
{
    char p[0x106];
    unsigned char tableIndex;
};
struct D2UnitStrc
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
    D2UnitStrc** data;
    unsigned long long count;
    long long capacity;
};
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char p0, int p1);   // 0x140067390
int TargetXY(Game*, D2UnitStrc*, int*, int*);           // 0x140368A20
struct Event_140362E60;
struct Game_140362E60;
Event_140362E60* AllocSearch(Game_140362E60* pGame, D2UnitStrc* pUnit, int nThird, int nFirst, int nSecond);   // 0x0000000140362E60
int Hostile(Game* p0, D2UnitStrc* p1, D2UnitStrc* p2, bool p3);   // 0x14032E420
int CanApply(Game*, D2UnitStrc*, D2UnitStrc*);                // 0x14040F150
struct Event_140392720;
void ApplyState(Event_140392720*); // 0x140363230
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x14075F1C0
struct Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x140B3AC60
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
// Non-original ordinary constructor boundary initializes every real48B field; no extra storage or uses.
struct Curse
{
    D2UnitStrc* caster;
    D2UnitStrc* target;
    int skill, level, duration, stat, value, state;
    void* remove;
};
inline unsigned char Version(D2UnitStrc* u)
{
    if (!u)
        return 0;
    return u->tableIndex;
}
// Non-original explicit publication phase uses only the actual initialized48B fields, preserving the source parameter expressions.
inline void ApplyParams(D2UnitStrc* u, D2UnitStrc* target, int skill, int level)
{
    auto r = reinterpret_cast<SkillRecord*>(((void*)sub_0000000140067390(Version(u), skill)));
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
    ApplyState(reinterpret_cast<Event_140392720*>(&c));
}
// Non-original opaque allocator interface view; actual source UnitFindData owns data unless capacity highbit, then pool-deletes its real object.
inline void FreeSearch(Search* p)
{
    sub_000000014075F1C0();
    if (p->capacity >= 0)
    {
        auto data = p->data;
        ((Allocator*)sub_0000000140B3AC60())->Free(data);
        p->data = nullptr;
    }
    reinterpret_cast<Allocator*>((char*)&allocator)->Free(p);
}
// 0x140431760
int FetishAura(Game* g, D2UnitStrc* u, int skill, int level)
{
    int x, y;
    if (!TargetXY(g, u, &x, &y))
        return 0;
    if (u)
        u->flags |= 0x40;
    auto r = reinterpret_cast<SkillRecord*>(((void*)sub_0000000140067390(g->tableIndex, skill)));
    int size = r->param3 + 2 * level;
    auto search = ((Search*)AllocSearch((Game_140362E60*)g, u, size, x, y));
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
