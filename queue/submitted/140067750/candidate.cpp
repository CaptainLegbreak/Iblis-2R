// The Debug build's source for this function (Iblis-2R-Debug 0x14039AB00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403A1400 {
extern char g_0000000141DD0B10[];   // 0x0000000141DD0B10
// iblis: differs the debug build's source gives it this type

static __forceinline void* sub_00000001403A1400(int nArg1)
{
    return (void*)((long long)g_0000000141DD0B10 + (long long)nArg1 * 0x400);
}

}
namespace dbg_1403A16F0 {
struct Object_1403A16F0;
struct Object_1403A16F0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    int n08;                                // 0x08
    char _unk0x0C[0x14C];
    Object_1403A16F0* p158;                 // 0x158
};

struct Unit_140067700;
void sub_0000000140069B10(Unit_140067700*);   // 0x0000000140069B10
static __forceinline void Call_sub_0000000140069B10(void* a0) { sub_0000000140069B10((Unit_140067700*)a0); }

static __forceinline void sub_00000001403A16F0(Object_1403A16F0** pArg1, int nArg2, int nArg3, int nArg4)
{
    Object_1403A16F0* pLocal1 = pArg1[nArg2];
    Object_1403A16F0* pLocal2 = nullptr;
    while (pLocal1)
    {
        if (pLocal1->n08 == nArg3 && pLocal1->n00 == nArg4)
            break;
        pLocal2 = pLocal1;
        pLocal1 = pLocal1->p158;
    }
    if (!pLocal1)
        return;
    if (!pLocal2 && !pLocal1)
        return;
    if (!pLocal2)
        pArg1[nArg2] = pLocal1->p158;
    else
        pLocal2->p158 = pLocal1->p158;
    Call_sub_0000000140069B10(pLocal1);
}

}
struct Object_1403A16F0;

static __forceinline void* sub_00000001403A1400(int a0) { return (void*)dbg_1403A1400::sub_00000001403A1400(a0); }
static __forceinline void sub_00000001403A16F0(Object_1403A16F0** a0, int a1, int a2, int a3, void* a4, int a5) { dbg_1403A16F0::sub_00000001403A16F0((dbg_1403A16F0::Object_1403A16F0**)a0, a1, a2, a3); }

// 0x0000000140067750
void CUNIT_RemoveServerSideUnit(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 127;
    void* pLocal2 = sub_00000001403A1400(nArg2);
    sub_00000001403A16F0((Object_1403A16F0**)pLocal2, nLocal1, nArg1, nArg2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\CUnit.cpp", 343);
}
