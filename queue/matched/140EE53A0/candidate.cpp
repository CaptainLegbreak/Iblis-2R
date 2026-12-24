// 0x0000000140EE53A0  copy-construct a settings block from another, then apply an extra argument
#include <intrin.h>
#include <new>

struct Counted_1405A5040;
struct Ref_1405A5040
{
    Counted_1405A5040* pObj;
    Ref_1405A5040* sub_00000001405A5040(const Ref_1405A5040* pOther);   // 0x00000001405A5040
    Ref_1405A5040(const Ref_1405A5040& o) { sub_00000001405A5040(&o); }
};

struct Shared_140EE53A0
{
    void* pVtbl;
    long nRefs;
};

struct SharedRef_140EE53A0
{
    Shared_140EE53A0* p;
    SharedRef_140EE53A0(const SharedRef_140EE53A0& o) : p(o.p) { if (p) _InterlockedIncrement(&p->nRefs); }
};

struct Pair_140EE53A0
{
    void* p0;
    void* p8;
    Pair_140EE53A0(const Pair_140EE53A0& o) : p0(0), p8(0) { p8 = o.p8; p0 = o.p0; }
};

struct Tail_140EE5560;
Tail_140EE5560* sub_0000000140EE5560(Tail_140EE5560* pThis, const Tail_140EE5560* pOther);   // 0x0000000140EE5560
struct Tail_140EE5560
{
    char _unk[0x10];
    Tail_140EE5560(const Tail_140EE5560& o) { sub_0000000140EE5560(this, &o); }
};

struct Settings_140EE53A0
{
    unsigned int nFlags;
    Pair_140EE53A0 tPair08;
    Pair_140EE53A0 tPair18;
    Pair_140EE53A0 tPair28;
    Pair_140EE53A0 tPair38;
    void* p48;
    int n50;
    void* p58;
    void* p60;
    Ref_1405A5040 tRefs[2];
    SharedRef_140EE53A0 tShared;
    Tail_140EE5560 tTail;
};

struct Settings_14077DC50;
void sub_000000014077DC50(Settings_14077DC50* pThis, const Settings_14077DC50* pOther);   // 0x000000014077DC50

// 0x0000000140EE53A0
Settings_140EE53A0* sub_0000000140EE53A0(Settings_140EE53A0* pThis, const Settings_140EE53A0* pOther, const Settings_14077DC50* pArg)
{
    new (pThis) Settings_140EE53A0(*pOther);
    sub_000000014077DC50(reinterpret_cast<Settings_14077DC50*>(pThis), pArg);
    return pThis;
}
