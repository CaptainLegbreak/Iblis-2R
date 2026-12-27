// The Debug build's source for this function (Iblis-2R-Debug 0x140A8CFB0) with the calls the Release build inlines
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
namespace dbg_140AC8AA0 {
static __forceinline long long sub_0000000140AC8AA0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140AC97F0 {
struct Object_140AC97F0;
struct Object_140AC97F0_1;
struct Object_140AC97F0_1
{
    Object_140AC97F0* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_140AC97F0
{
    char _unk0x00[0x150];
};

static __forceinline void* sub_0000000140AC97F0(Object_140AC97F0_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
struct D2DataTablesStrc;
struct Object_140A8CFB0;
struct Object_140A8CFB0_1;
struct Object_140AC97F0_1;
struct Object_140A8CFB0_1
{
    unsigned short n00;                     // 0x00
    char _unk0x02[0xA];
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    char _unk0x14[0x8];
    int n1C;                                // 0x1C
    char _unk0x20[0x130];
};
struct Object_140A8CFB0
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x130];
    unsigned char n150;                     // 0x150
};
struct D2DataTablesStrc
{
    char _unk0x00[0x520];
    unsigned char n520;                     // 0x520
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140AC8AA0(void* a0) { return (void*)(unsigned long long)dbg_140AC8AA0::sub_0000000140AC8AA0((char*)a0); }
static __forceinline void* sub_0000000140AC97F0(Object_140AC97F0_1* a0) { return (void*)dbg_140AC97F0::sub_0000000140AC97F0((dbg_140AC97F0::Object_140AC97F0_1*)a0); }

// 0x000000014026DFA0
void* sub_000000014026DFA0(unsigned char nArg1, int nArg2, int nArg3, int nArg4, Object_140A8CFB0* pArg5)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    ++nArg3;
    ++nArg4;
    unsigned short nLocal2 = (unsigned short)(nArg2 != 0 ? 100 : 0);
    int nLocal3 = 0;
    if (pArg5)
        nLocal3 = pArg5->n1C;
    for (Object_140A8CFB0_1* pLocal4 = pArg5 ? (Object_140A8CFB0_1*)(&pArg5->n150) : (Object_140A8CFB0_1*)sub_0000000140AC8AA0(&pLocal1->n520); (void*)pLocal4 != (void*)sub_0000000140AC97F0((Object_140AC97F0_1*)(&pLocal1->n520)); ++pLocal4)
    {
        if (pLocal4->n0C == nArg3 && pLocal4->n10 == nArg4 && pLocal4->n00 == nLocal2)
        {
            if (nLocal3 == 0)
                return pLocal4;
            else if (pLocal4->n1C == nLocal3)
                return pLocal4;
        }
    }
    return nullptr;
}
