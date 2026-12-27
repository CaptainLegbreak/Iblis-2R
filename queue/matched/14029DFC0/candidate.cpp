#include <stdarg.h>
// The Debug build's source for this function (Iblis-2R-Debug 0x140B3A490) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdarg>
#include <cstdlib>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
#include "D2Assert.h"
#define D2HALT_() (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1))
namespace dbg_1409AD400 {
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409AD400;
struct Object_1409AD400
{
    char _unk0x00[0x50];
    int n58;                                // 0x50
    char _unk0x54[0x20];
    int n7C;                                // 0x74
};

void sub_00000001409AC000();
struct Room;
void DRLGACTIVATE_CreateRoom(unsigned char, Room*);   // 0x000000014027FA30
static __forceinline void Call_DRLGACTIVATE_CreateRoom(unsigned char a0, void* a1) { DRLGACTIVATE_CreateRoom((unsigned char)a0, (Room*)a1); }
struct D2DrlgRoomStrc;
void DRLGPRESET_SpawnHardcodedPresetUnits(unsigned char, D2DrlgRoomStrc*);   // 0x00000001402A18F0
static __forceinline void Call_DRLGPRESET_SpawnHardcodedPresetUnits(unsigned char a0, void* a1) { DRLGPRESET_SpawnHardcodedPresetUnits((unsigned char)a0, (D2DrlgRoomStrc*)a1); }
struct D2DrlgRoomStrc;
void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char, D2DrlgRoomStrc*);   // 0x00000001402B3C30
static __forceinline void Call_DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char a0, void* a1) { DRLGROOMTILE_LoadDT1FilesForRoom((unsigned char)a0, (D2DrlgRoomStrc*)a1); }

static __forceinline void* sub_00000001409AD400(unsigned char nArg1, Object_1409AD400* pArg2)
{
    if (!(pArg2->n58 & 0x1000000))
        Call_DRLGROOMTILE_LoadDT1FilesForRoom(nArg1, pArg2);
    if (!(pArg2->n58 & 0x2000000) && pArg2->n7C == 2)
        Call_DRLGPRESET_SpawnHardcodedPresetUnits(nArg1, pArg2);
    if (!(pArg2->n58 & 0x100000))
        Call_DRLGACTIVATE_CreateRoom(nArg1, pArg2);
    return pArg2;
}
#undef BC_ASSERT_FAIL
#undef BC_ASSERT
}
namespace dbg_140A2A710 {
#define BC_ASSERT_FAIL(text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140A2A710;
struct Object_140A2A710
{
    char _unk0x00[0x50];
    int n58;                                // 0x50
};

void sub_00000001409AC000();

static __forceinline int sub_0000000140A2A710(Object_140A2A710* pArg1)
{
    return pArg1->n58 & 0x30000;
}
#undef BC_ASSERT_FAIL
#undef BC_ASSERT
}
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
namespace dbg_140A89A50 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_140A89A50
{
    char aData[0x168];
};
struct Vector_140A89A50
{
    Element_140A89A50* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140A89A50& operator[](unsigned long long n);
};

__forceinline Element_140A89A50& Vector_140A89A50::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140A8C910 {
static __forceinline long long sub_0000000140A8C910(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140A82780 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct Object_140A82780;
struct Object_140A82780
{
    char _unk0x00[0x1528];
    unsigned char n1528;                // 0x1528
};

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140A89A50(void* a0, void* a1) { return (void*)&((dbg_140A89A50::Vector_140A89A50*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140A8C910(void* a0) { return (void*)(unsigned long long)dbg_140A8C910::sub_0000000140A8C910((char*)a0); }

static __forceinline void* sub_0000000140A82780(unsigned char nArg1, unsigned int nArg2)
{
    Object_140A82780* pLocal1 = (Object_140A82780*)DataTablesGetInstance(nArg1);
    D2_ASSERT((void*)(unsigned long long)nArg2 < sub_0000000140A8C910(&pLocal1->n1528));
    void* pLocal2 = &pLocal1->n1528;
    return sub_0000000140A89A50(pLocal2, (void*)(unsigned long long)nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A82890 {
struct D2DataTablesStrc;
struct Object_140A82890;
struct Object_140A82890
{
    char _unk0x00[0x1528];
    unsigned char n1528;                    // 0x1528
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int sub_0000000140A8C910(void* a0) { return (int)dbg_140A8C910::sub_0000000140A8C910((char*)a0); }

static __forceinline int DataTablesGetNumObjects(unsigned char nArg1)
{
    Object_140A82890* pLocal1 = (Object_140A82890*)DATATBLS_GetDataTables(nArg1);
    return sub_0000000140A8C910(&pLocal1->n1528);
}

}
struct Object_1409AD400;
struct Object_140B3A490;
struct Object_140B3A490_1;
struct Object_140B3A490_2;
struct Object_140B3A490_3;
struct Object_140B3A490_3
{
    char _unk0x00[0x127];
    unsigned char n127;                     // 0x127
};
struct Object_140B3A490_2
{
    Object_140B3A490_3* p00;                // 0x00
    void* _unk0x08[1];
};
struct Object_140B3A490_1
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
    int n08;                                // 0x08
    char _unk0x0C[0x4];
    Object_140B3A490_1* p10;                // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
};
struct Object_140B3A490
{
    char _unk0x00[0x10];
    Object_1409AD400* p10;                  // 0x10
};
struct Object_1409AD400
{
    char _unk0x00[0x48];
    Object_1409AD400* p50;                  // 0x48
    char _unk0x50[0x10];
    int n68;                                // 0x60
    int n6C;                                // 0x64
    char _unk0x68[0x30];
    Object_140B3A490_1* pA0;                // 0x98
};

static __forceinline void* sub_00000001409AD400(unsigned char a0, Object_1409AD400* a1) { return (void*)dbg_1409AD400::sub_00000001409AD400((unsigned char)a0, (dbg_1409AD400::Object_1409AD400*)a1); }
static __forceinline int sub_0000000140A2A710(void* a0) { return dbg_140A2A710::sub_0000000140A2A710((dbg_140A2A710::Object_140A2A710*)a0); }
static __forceinline void* sub_0000000140A82780(unsigned char a0, int a1) { return (void*)dbg_140A82780::sub_0000000140A82780((unsigned char)a0, (unsigned int)a1); }
static __forceinline int DataTablesGetNumObjects(unsigned char a0) { return dbg_140A82890::DataTablesGetNumObjects((unsigned char)a0); }

// 0x000000014029DFC0
void* sub_000000014029DFC0(unsigned char nArg1, Object_140B3A490* pArg2, int* pArg3, int* pArg4)
{
    Object_1409AD400* pLocal1 = pArg2->p10;
    while (pLocal1)
    {
        if (sub_0000000140A2A710(pLocal1))
        {
            sub_00000001409AD400(nArg1, pLocal1);
            Object_140B3A490_1* pLocal2 = pLocal1->pA0;
            while (pLocal2)
            {
                Object_140B3A490_2 tLocal3;
                if (pLocal2->n20 == 2 && pLocal2->n04 < DataTablesGetNumObjects(nArg1) && (tLocal3.p00 = (Object_140B3A490_3*)sub_0000000140A82780(nArg1, pLocal2->n04))->n127 & 0x40)
                {
                    *pArg3 = pLocal2->n08 / 5 + pLocal1->n68;
                    *pArg4 = pLocal2->n24 / 5 + pLocal1->n6C;
                    return pLocal1;
                }
                pLocal2 = pLocal2->p10;
            }
            return pLocal1;
        }
        pLocal1 = pLocal1->p50;
    }
    return nullptr;
}
