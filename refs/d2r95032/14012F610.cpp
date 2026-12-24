struct Data { char gap[0x10]; short total; char gap12[2]; float current; int elapsed; char gap1C[0x3C - 0x1C]; int nMode; };
struct Unit { int type, classId; char gap8[4]; int nIndex; Data* data; };
struct Object140128690;
void sub_00000001401300B0(Object140128690*, float); // 0x1401300B0
extern "C" float ceilf(float); // 0x1415A72F8
void sub_000000014028DB20(Unit* unit, Unit* other);   // 0x000000014028DB20
Unit* sub_000000014012F2A0(Unit* pUnit);   // 0x000000014012F2A0

extern void* g_000000014171C840[];   // 0x000000014171C840
extern void* g_000000014171C870[];   // 0x000000014171C870

// Two small callables handed to 0x1402D8A00: the first carries the unit's index.
struct IndexCallback_14012F610
{
    const void* pVtbl;
    int nIndex;
    int nPad0C;
    void* aStorage[3];
    IndexCallback_14012F610(int n) { nIndex = n; pVtbl = g_000000014171C840; }
};
struct Callback_14012F610
{
    const void* pVtbl;
    void* aStorage[4];
    Callback_14012F610() : pVtbl(g_000000014171C870) {}
};
bool sub_00000001402D8A00(Unit* pUnit, int nValue, const IndexCallback_14012F610& tFirst, const Callback_14012F610& tSecond);   // 0x00000001402D8A00

struct Entry_14012F610
{
    int nValue;
    char pad04[0x0C];
};
extern Entry_14012F610 g_00000001419E6838[];   // 0x00000001419E6838

inline Data* MissileData(Unit* u) { if (!u) return nullptr; if (u->type != 3) return nullptr; return u->data; }
inline void SetElapsed(Unit* u, int n) { auto d = MissileData(u); if (d) d->elapsed = n; }
inline int Remaining(Unit* u) { if (!u || u->type != 3) return 0; auto d = u->data; if (!d) return 0; return d->total - (int)ceilf(d->current / 40.0f); }
inline void FollowTarget(Unit* u) { Unit* pTarget = sub_000000014012F2A0(u); if (pTarget) sub_000000014028DB20(u, pTarget); }

// Missile update: a missile in mode 1 updates, then follows its target only when 0x1402D8A00 lets it; any other unit
// follows its target first, refreshes the elapsed frames, then updates.
// 0x000000014012F610
void sub_000000014012F610(Unit* u, float delta)
{
    Data* d = MissileData(u);
    if (d && d->nMode == 1)
    {
        sub_00000001401300B0((Object140128690*)u, delta);
        int nValue = g_00000001419E6838[u->nIndex].nValue;
        Callback_14012F610 tSecond;
        IndexCallback_14012F610 tFirst(u->nIndex);
        if (sub_00000001402D8A00(u, nValue, tFirst, tSecond))
            FollowTarget(u);
        return;
    }
    FollowTarget(u);
    SetElapsed(u, Remaining(u));
    sub_00000001401300B0((Object140128690*)u, delta);
}
