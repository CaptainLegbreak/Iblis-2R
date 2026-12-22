// 0x0000000140F696D0  copy-construct a settings block from another, then apply an extra argument
#include <intrin.h>
#include <new>

struct Counted_140614030;
struct Ref_140614030
{
    Counted_140614030* pObj;
    Ref_140614030* sub_0000000140614030(const Ref_140614030* pOther);   // 0x0000000140614030
    Ref_140614030(const Ref_140614030& o) { sub_0000000140614030(&o); }
};

struct Shared_140F696D0
{
    void* pVtbl;
    long nRefs;
};

struct SharedRef_140F696D0
{
    Shared_140F696D0* p;
    SharedRef_140F696D0(const SharedRef_140F696D0& o) : p(o.p) { if (p) _InterlockedIncrement(&p->nRefs); }
};

struct Pair_140F696D0
{
    void* p0;
    void* p8;
    Pair_140F696D0(const Pair_140F696D0& o) : p0(0), p8(0) { p8 = o.p8; p0 = o.p0; }
};

struct Tail_140F69890;
Tail_140F69890* sub_0000000140F69890(Tail_140F69890* pThis, const Tail_140F69890* pOther);   // 0x0000000140F69890
struct Tail_140F69890
{
    char _unk[0x10];
    Tail_140F69890(const Tail_140F69890& o) { sub_0000000140F69890(this, &o); }
};

struct Settings_140F696D0
{
    unsigned int nFlags;
    Pair_140F696D0 tPair08;
    Pair_140F696D0 tPair18;
    Pair_140F696D0 tPair28;
    Pair_140F696D0 tPair38;
    void* p48;
    int n50;
    void* p58;
    void* p60;
    Ref_140614030 tRefs[2];
    SharedRef_140F696D0 tShared;
    Tail_140F69890 tTail;
};

struct Settings_1407EED70;
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

// 0x0000000140F696D0
Settings_140F696D0* sub_0000000140F696D0(Settings_140F696D0* pThis, const Settings_140F696D0* pOther, const Settings_1407EED70* pArg)
{
    new (pThis) Settings_140F696D0(*pOther);
    sub_00000001407EED70(reinterpret_cast<Settings_1407EED70*>(pThis), pArg);
    return pThis;
}
