// The Debug build's source for this function (Iblis-2R-Debug 0x1409AFA00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_1409C6510 {
struct Object_1409C6510;
struct Object_1409C6510
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
};

static __forceinline bool sub_00000001409C6510(int* pArg1, Object_1409C6510* pArg2)
{
    return pArg2->n04 == *pArg1;
}

}
namespace dbg_1409C0A30 {
struct Object_1409C6510;
struct Object_1409C0A30;
struct Object_1409C0A30
{
    char _unk0x00[0x1AC];
    unsigned char n1AC;                 // 0x1AC
};

static __forceinline bool sub_00000001409C6510(int* a0, Object_1409C6510* a1) { return dbg_1409C6510::sub_00000001409C6510((int*)a0, (dbg_1409C6510::Object_1409C6510*)a1); }

static __forceinline void* sub_00000001409C0A30(Object_1409C0A30* pArg1, void* pArg2, int nArg3)
{
    for (; pArg1 != pArg2; pArg1 = (Object_1409C0A30*)(&pArg1->n1AC))
    {
        if (sub_00000001409C6510(&nArg3, (Object_1409C6510*)pArg1))
        {
            break;
        }
    }
    return pArg1;
}

}
namespace dbg_1409C25E0 {
static __forceinline void* sub_00000001409C25E0(int* pArg1, int* pArg2)
{
    *pArg1 = *pArg2;
    return pArg1;
}

}
namespace dbg_1409CC1E0 {
static __forceinline long long sub_00000001409CC1E0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1409CCAB0 {
struct Object_1409CCAB0;
struct Object_1409CCAB0_1;
struct Object_1409CCAB0_1
{
    Object_1409CCAB0* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_1409CCAB0
{
    char _unk0x00[0x1AC];
};

static __forceinline void* sub_00000001409CCAB0(Object_1409CCAB0_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
struct D2DataTablesStrc;
struct Object_1409CCAB0_1;
struct D2DataTablesStrc
{
    char _unk0x00[0x14B8];
    unsigned char n14B8;                    // 0x14B8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_00000001409C0A30(void* a0, void* a1, int a2) { return (void*)dbg_1409C0A30::sub_00000001409C0A30((dbg_1409C0A30::Object_1409C0A30*)a0, (void*)a1, a2); }
static __forceinline void* sub_00000001409C25E0(void* a0, void* a1) { return (void*)dbg_1409C25E0::sub_00000001409C25E0((int*)a0, (int*)a1); }
static __forceinline void* sub_00000001409CC1E0(void* a0) { return (void*)(unsigned long long)dbg_1409CC1E0::sub_00000001409CC1E0((char*)a0); }
static __forceinline void* sub_00000001409CCAB0(Object_1409CCAB0_1* a0) { return (void*)dbg_1409CCAB0::sub_00000001409CCAB0((dbg_1409CCAB0::Object_1409CCAB0_1*)a0); }

// 0x0000000140259880
void* sub_0000000140259880(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    int nLocal2;
    int nLocal3 = *(int*)sub_00000001409C25E0(&nLocal2, &nArg2);
    int nLocal4 = nLocal3;
    void* pLocal5 = sub_00000001409CCAB0((Object_1409CCAB0_1*)(&pLocal1->n14B8));
    void* pLocal6 = sub_00000001409CC1E0(&pLocal1->n14B8);
    void* pLocal7 = sub_00000001409C0A30(pLocal6, pLocal5, nLocal4);
    return pLocal7 == sub_00000001409CCAB0((Object_1409CCAB0_1*)(&pLocal1->n14B8)) ? nullptr : pLocal7;
}
