// The Debug build's source for this function (Iblis-2R-Debug 0x1414461C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_141444430 {
struct Object_141444430;
struct Object_141444430
{
    char _unk0x00[0x1C];
    float f11C;                             // 0x11C
    char _unk0x120[0x4];
    float f124;                             // 0x124
};

static __forceinline float sub_0000000141444430(Object_141444430* pArg1, float fArg2)
{
    float fLocal1 = fArg2;
    if (pArg1->f11C > fLocal1 && pArg1->f124 - fLocal1 >= 6.2831855f)
        fLocal1 += 6.2831855f;
    else if (fLocal1 > pArg1->f124 && fLocal1 - pArg1->f11C >= 6.2831855f)
        fLocal1 -= 6.2831855f;
    return fLocal1;
}

}
namespace dbg_1414454C0 {
struct Object_1414454C0;
struct Object_1414454C0
{
    char _unk0x00[0x1C];
    float f11C;                             // 0x11C
    char _unk0x120[0x4];
    float f124;                             // 0x124
    char _unk0x128[0x8];
    float f130;                             // 0x130
    float f134;                             // 0x134
};

static __forceinline float sub_0000000141444430(void* a0, float a1) { return dbg_141444430::sub_0000000141444430((dbg_141444430::Object_141444430*)a0, a1); }

static __forceinline bool sub_00000001414454C0(Object_1414454C0* pArg1)
{
    float fLocal1 = sub_0000000141444430(pArg1, pArg1->f134 + pArg1->f130);
    return fLocal1 >= pArg1->f11C && pArg1->f124 >= fLocal1;
}

}
namespace dbg_1414444E0 {
struct Object_1414444E0;
struct Object_1414444E0
{
    char _unk0x00[0x30];
    float f130;                             // 0x130
    float f134;                             // 0x134
};

static __forceinline float sub_0000000141444430(void* a0, float a1) { return dbg_141444430::sub_0000000141444430((dbg_141444430::Object_141444430*)a0, a1); }

static __forceinline void sub_00000001414444E0(Object_1414444E0* pArg1, float fArg2)
{
    pArg1->f134 = sub_0000000141444430(pArg1, fArg2 + pArg1->f130);
}

}
namespace dbg_14144F2A0 {
struct Object_14144F2A0;
struct Object_14144F2A0
{
    char _unk0x00[0x20];
    float f120;                             // 0x120
};

static __forceinline void sub_00000001414444E0(void* a0, float a1) { dbg_1414444E0::sub_00000001414444E0((dbg_1414444E0::Object_1414444E0*)a0, a1); }

static __forceinline void sub_000000014144F2A0(Object_14144F2A0* pArg1)
{
    sub_00000001414444E0(pArg1, pArg1->f120);
}

}
namespace dbg_1414508E0 {
static __forceinline long long sub_00000001414508E0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_141450C00 {
struct Object_140397860;
struct Object_140397860
{
    void** p00;                             // 0x00
    long long n08;                          // 0x08
};

static __forceinline void* sub_0000000141450C00(Object_140397860* pArg1)
{
    return &pArg1->p00[pArg1->n08];
}

}
struct Object_14144F2A0;
struct Object_14144F2A0
{
    char _unk0x00[0xC];
    int n10C;                               // 0x10C
};

static __forceinline bool sub_00000001414454C0(void* a0) { return dbg_1414454C0::sub_00000001414454C0((dbg_1414454C0::Object_1414454C0*)a0); }
static __forceinline void sub_000000014144F2A0(Object_14144F2A0* a0) { dbg_14144F2A0::sub_000000014144F2A0((dbg_14144F2A0::Object_14144F2A0*)a0); }
static __forceinline void* sub_00000001414508E0(void* a0) { return (void*)(unsigned long long)dbg_1414508E0::sub_00000001414508E0((char*)a0); }
static __forceinline void* sub_0000000141450C00(void* a0) { return (void*)dbg_141450C00::sub_0000000141450C00((dbg_141450C00::Object_140397860*)a0); }

// 0x0000000140590800
bool sub_0000000140590800(void* pArg1, void* pArg2, unsigned char* pArg3)
{
    bool bLocal1 = true;
    void* pLocal2 = pArg2;
    Object_14144F2A0** pLocal3 = (Object_14144F2A0**)sub_00000001414508E0(pLocal2);
    for (Object_14144F2A0** pLocal4 = (Object_14144F2A0**)sub_0000000141450C00(pLocal2); pLocal3 != pLocal4; ++pLocal3)
    {
        Object_14144F2A0* pLocal5 = *pLocal3;
        if (!sub_00000001414454C0(pLocal5))
        {
            if (pLocal5->n10C == 1)
            {
                bLocal1 = false;
                sub_000000014144F2A0(pLocal5);
            }
            else if (pLocal5->n10C == 2)
            {
                bLocal1 = false;
                *pArg3 = 1;
            }
        }
    }
    return bLocal1;
}
