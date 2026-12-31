// The body of a function this one calls: the release was linked with it known, so its registers are known too.
// The Debug build's source for this function (Iblis-2R-Debug 0x143FE0EE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143CB7840 {
struct Object_1403999F0;
struct Object_1403999F0
{
    char _unk0x00[0x4];
    unsigned char n04;                      // 0x04
};

static __forceinline void sub_0000000143CB7840(Object_1403999F0* pArg1)
{
    if (pArg1->n04 != 0 && 0 != 0)
    pArg1->n04 = 0;
}

}
namespace dbg_143CAB8F0 {
struct UNIT;

static __forceinline UNIT* sub_0000000143CB7840(UNIT* a0) { dbg_143CB7840::sub_0000000143CB7840((dbg_143CB7840::Object_1403999F0*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000143CAB8F0(UNIT* pUnit)
{
    return sub_0000000143CB7840(pUnit);
}

}
namespace dbg_143CAD270 {
struct Object_140485680;
struct Object_140485680
{
    char _unk0x00[0xC];
    unsigned char n0C;                      // 0x0C
};

static __forceinline void* sub_0000000143CAB8F0(void* a0) { return (void*)dbg_143CAB8F0::sub_0000000143CAB8F0((dbg_143CAB8F0::UNIT*)a0); }

static __forceinline void* sub_0000000143CAD270(Object_140485680* pArg1)
{
    return sub_0000000143CAB8F0(&pArg1->n0C);
}

}
namespace dbg_143CD5640 {
struct Object_14040D940;
struct Object_14040D940
{
    char _unk0x00[0x4];
    unsigned char n04;                      // 0x04
};

static __forceinline void* sub_0000000143CD5640(Object_14040D940* pArg1)
{
    pArg1->n04 = 0;
    return pArg1;
}

}
namespace dbg_143CD5E70 {
struct Object_143CD5E70;
struct Object_143CD5E70
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
    unsigned char n09;                      // 0x09
    char _unk0x0A[0x2];
    unsigned char n0C;                      // 0x0C
};

static __forceinline void* sub_0000000143CD5640(void* a0) { return (void*)dbg_143CD5640::sub_0000000143CD5640((dbg_143CD5640::Object_14040D940*)a0); }

static __forceinline void* sub_0000000143CD5E70(Object_143CD5E70* pArg1)
{
    pArg1->p00 = nullptr;
    pArg1->n08 = 0;
    pArg1->n09 = 0;
    sub_0000000143CD5640(&pArg1->n0C);
    return pArg1;
}

}
struct Object_143FE0EE0;
struct Object_143FE0EE0_1;
struct Object_143FE0EE0_1
{
    char _unk0x00[0x1C0];
    int n1C0;                               // 0x1C0
};
struct Object_143FE0EE0
{
    char _unk0x00[0x18];
};

void* sub_00000001403BE2E0(void*, void*);
static __forceinline void sub_0000000143CAD270(void* a0) { dbg_143CAD270::sub_0000000143CAD270((dbg_143CAD270::Object_140485680*)a0); }
static __forceinline void* sub_0000000143CD5E70(void* a0) { return (void*)dbg_143CD5E70::sub_0000000143CD5E70((dbg_143CD5E70::Object_143CD5E70*)a0); }
struct LadderPanel_140CAD8A0;
void sub_0000000140CAD8A0(LadderPanel_140CAD8A0*, int);   // 0x0000000140CAD8A0
static __forceinline void Ask_sub_0000000140CAD8A0(LadderPanel_140CAD8A0* a0, int a1) { return sub_0000000140CAD8A0(a0, a1); }
static __forceinline void Call_sub_0000000140CAD8A0(void* a0, int a1) { Ask_sub_0000000140CAD8A0((LadderPanel_140CAD8A0*)a0, a1); }
struct LadderPanel_140CAD8A0;
struct LadderKey_140CAD8A0;
void sub_0000000140CAEEE0(LadderPanel_140CAD8A0*, LadderKey_140CAD8A0*);   // 0x0000000140CAEEE0
static __forceinline void Call_sub_0000000140CAEEE0(void* a0, void* a1) { sub_0000000140CAEEE0((LadderPanel_140CAD8A0*)a0, (LadderKey_140CAD8A0*)a1); }

// 0x0000000140CAD820
void sub_0000000140CAD820(Object_143FE0EE0_1* pArg1, int nArg2)
{
    Object_143FE0EE0 tLocal1;
    sub_0000000143CD5E70(&tLocal1);
    Call_sub_0000000140CAEEE0(pArg1, &tLocal1);
    int nCount = pArg1->n1C0 + nArg2;
    if (nArg2 < 0 && nCount <= 1)
        nCount = 1;
    Call_sub_0000000140CAD8A0(pArg1, nCount);
    sub_0000000143CAD270(&tLocal1);
}

