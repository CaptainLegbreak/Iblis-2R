// The Debug build's source for this function (Iblis-2R-Debug 0x1406983C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1404B9340 {
extern unsigned short g_0000000141DEBCF4;   // 0x0000000141DEBCF4

static __forceinline unsigned short sub_00000001404B9340()
{
    return g_0000000141DEBCF4;
}

}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F4C50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ItemData;
struct UNIT;
struct UNIT
{
    char _unk0x00[0x10];
    int* pMonsterData;                      // 0x10
};

static __forceinline ItemData* UnitGetItemData(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A40170 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x18];
    int n20;                                // 0x20
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int ITEMSDataTestFlagsDebug(UNIT* hItem, int nArg2, int nArg3, void* pArg4)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->n20 & nArg2;
}
#undef BC_ASSERT
}
struct D2ItemsTxt;
struct UNIT;
struct D2ItemsTxt
{
    char _unk0x00[0x80];
    int n80;                                // 0x80
};

extern int g_0000000141DEBE60;   // 0x0000000141DEBE60
static __forceinline unsigned short sub_00000001404B9340() { return (unsigned short)dbg_1404B9340::sub_00000001404B9340(); }
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int ITEMSDataTestFlagsDebug(void* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }
int sub_000000014022DDC0(void*);   // 0x000000014022DDC0
struct D2UnitStrc;
int sub_000000014022E140(D2UnitStrc*);   // 0x000000014022E140
static __forceinline int Call_sub_000000014022E140(void* a0) { return (int)sub_000000014022E140((D2UnitStrc*)a0); }
struct D2UnitStrc;
int sub_000000014022DFF0(D2UnitStrc*);   // 0x000000014022DFF0
static __forceinline int Call_sub_000000014022DFF0(void* a0) { return (int)sub_000000014022DFF0((D2UnitStrc*)a0); }

// 0x0000000140166450
bool USEITEM_ClickMsg(UNIT* pArg1)
{
    bool bLocal1 = false;
    if (pArg1)
    {
        unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
        D2ItemsTxt* pLocal3 = Call_sub_0000000140214DE0(nLocal2, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\ImbueItemsPanel.cpp", 445));
        if (pLocal3 && ITEMSDataTestFlagsDebug(pArg1, 16, 446, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\ImbueItemsPanel.cpp"))
        {
            if (g_0000000141DEBE60 == 1)
            {
                if ((short)sub_00000001404B9340() == 154 && sub_000000014022DDC0(pArg1))
                    bLocal1 = true;
                else if ((short)sub_00000001404B9340() == 511 && Call_sub_000000014022E140(pArg1))
                    bLocal1 = true;
                else if ((short)sub_00000001404B9340() == 512 && Call_sub_000000014022DFF0(pArg1))
                    bLocal1 = true;
            }
            else if (g_0000000141DEBE60 == 0 && pLocal3->n80 == 0x20747368)
                bLocal1 = true;
        }
    }
    return bLocal1;
}
