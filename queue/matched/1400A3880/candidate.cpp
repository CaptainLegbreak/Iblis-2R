// The Debug build's source for this function (Iblis-2R-Debug 0x140415BE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1403823D0 {
static __forceinline int sub_00000001403823D0(void* pArg1)
{
    return 1;
}

}
namespace dbg_1403A6770 {
static __forceinline int sub_00000001403A6770(void* pArg1)
{
    return 1;
}

}
namespace dbg_1403D26B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001403823D0(void* a0) { return dbg_1403823D0::sub_00000001403823D0((void*)a0); }
static __forceinline int sub_00000001403A6770(void* a0) { return dbg_1403A6770::sub_00000001403A6770((void*)a0); }

static __forceinline int sub_00000001403D26B0(void* pArg1)
{
    unsigned int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((unsigned long long)nLocal1 == (unsigned long long)pArg1 && sub_00000001403A6770(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409105C0 {
static __forceinline long long sub_00000001409105C0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140910C90 {
static __forceinline long long sub_0000000140910C90(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14090B810 {
struct Object_14090B810;
struct Object_14090B810_1;
struct Object_14090B810_1
{
    unsigned char n00;                      // 0x00
};
struct Object_14090B810
{
    char _unk0x00[0x8];
    Object_14090B810_1* p08;                // 0x08
};

static __forceinline int sub_00000001403D26B0(void* a0) { return dbg_1403D26B0::sub_00000001403D26B0((void*)a0); }
static __forceinline void* sub_00000001409105C0(void* a0) { return (void*)(unsigned long long)dbg_1409105C0::sub_00000001409105C0((char*)a0); }
static __forceinline void* sub_0000000140910C90(void* a0) { return (void*)(unsigned long long)dbg_140910C90::sub_0000000140910C90((char*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014090B810(Object_14090B810* pArg1, int* pArg2)
{
    Object_14090B810* pLocal1 = pArg1;
    (void)(pLocal1 || (_wassert((const wchar_t*)L"ptRoom", (const wchar_t*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Dungeon\\Dungeon.cpp", 208), 0));
    *pArg2 = sub_00000001403D26B0(sub_0000000140910C90(&pLocal1->p08->n00));
    return sub_00000001409105C0(&pLocal1->p08->n00);
}
#undef _wassert
}
namespace dbg_14090B890 {
struct Object_14090B890;
struct Object_14090B890_1;
struct Object_14090B890_1
{
    char _unk0x00[0x20];
    unsigned char n20;                      // 0x20
};
struct Object_14090B890
{
    char _unk0x00[0x8];
    Object_14090B890_1* p08;                // 0x08
};

static __forceinline int sub_00000001403D26B0(void* a0) { return dbg_1403D26B0::sub_00000001403D26B0((void*)a0); }
static __forceinline void* sub_00000001409105C0(void* a0) { return (void*)(unsigned long long)dbg_1409105C0::sub_00000001409105C0((char*)a0); }
static __forceinline void* sub_0000000140910C90(void* a0) { return (void*)(unsigned long long)dbg_140910C90::sub_0000000140910C90((char*)a0); }
#define DebugTrace(...) ((void)0)

static __forceinline void* DungeonGetRoomFloorTiles(Object_14090B890* pArg1, int* pArg2)
{
    Object_14090B890* pLocal1 = pArg1;
    if (!pLocal1 || !pLocal1->p08)
    {
        if (!pLocal1)
            DebugTrace((char const*)"DungeonGetRoomFloorTiles()  ptRoom:nullptr");
        else
            DebugTrace((char const*)"DungeonGetRoomFloorTiles()  ptRoom:%p  ptRoom->ptTiles:%p", pLocal1, pLocal1->p08);
        *pArg2 = 0;
        return nullptr;
    }
    *pArg2 = sub_00000001403D26B0(sub_0000000140910C90(&pLocal1->p08->n20));
    return sub_00000001409105C0(&pLocal1->p08->n20);
}
#undef DebugTrace
}
namespace dbg_14090E3B0 {
struct Object_14090E3B0;
struct Object_14090E3B0
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
};

static __forceinline void* sub_000000014090E3B0(Object_14090E3B0* pArg1)
{
    Object_14090E3B0* pLocal1 = pArg1;
    return pLocal1->p18;
}

}
struct Object_140415BE0;
struct Object_140415BE0_1;
struct Object_140415BE0_2;
struct Object_14090B890;
struct Object_14090E3B0;
struct Object_140415BE0_2
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
    char _unk0x1C[0x2C];
};
struct Object_140415BE0_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0x27];
    unsigned char n30;                      // 0x30
    char _unk0x31[0x27];
    unsigned char n58;                      // 0x58
};
struct Object_140415BE0
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
    char _unk0x1C[0x2C];
};

extern bool g_0000000141C79047;   // 0x0000000141C79047
void sub_00000001400A1470(unsigned char, void*, void*, void*);   // 0x00000001400A1470
void sub_00000001400A3710(void*, void*);   // 0x00000001400A3710
static __forceinline void* sub_000000014090B810(void* a0, void* a1) { return (void*)dbg_14090B810::sub_000000014090B810((dbg_14090B810::Object_14090B810*)a0, (int*)a1); }
static __forceinline void* DungeonGetRoomFloorTiles(Object_14090B890* a0, int* a1) { return (void*)dbg_14090B890::DungeonGetRoomFloorTiles((dbg_14090B890::Object_14090B890*)a0, (int*)a1); }
static __forceinline void* sub_000000014090E3B0(Object_14090E3B0* a0) { return (void*)dbg_14090E3B0::sub_000000014090E3B0((dbg_14090E3B0::Object_14090E3B0*)a0); }

// 0x00000001400A3880
void sub_00000001400A3880(unsigned char nArg1, Object_14090E3B0* pArg2, int nArg3, Object_140415BE0_1* pArg4)
{
    void* pLocal1 = sub_000000014090E3B0(pArg2);
    unsigned int nLocal2 = 0;
    Object_140415BE0* pLocal3 = (Object_140415BE0*)DungeonGetRoomFloorTiles((Object_14090B890*)pArg2, (int*)(&nLocal2));
    for (unsigned int nLocal4 = 0; nLocal4 < nLocal2; ++nLocal4)
    {
        if (pLocal3[(unsigned long long)nLocal4].n18 & 8)
            continue;
        if (pLocal3[(unsigned long long)nLocal4].n18 & 0x20000 || g_0000000141C79047 || nArg3 != 0)
            sub_00000001400A1470(nArg1, &pLocal3[(unsigned long long)nLocal4], pLocal1, &pArg4->n08);
    }
    unsigned int nLocal5 = 0;
    Object_140415BE0_2* pLocal6 = (Object_140415BE0_2*)sub_000000014090B810(pArg2, &nLocal5);
    for (unsigned int nLocal7 = 0; nLocal7 < nLocal5; ++nLocal7)
    {
        if (pLocal6[(unsigned long long)nLocal7].n18 & 8)
            continue;
        if (pLocal6[(unsigned long long)nLocal7].n18 & 0x20000 || g_0000000141C79047 || nArg3 != 0)
            sub_00000001400A1470(nArg1, &pLocal6[(unsigned long long)nLocal7], pLocal1, &pArg4->n30);
    }
    sub_00000001400A3710(pArg2, &pArg4->n58);
}
