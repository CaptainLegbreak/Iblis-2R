// The Debug build's source for this function (Iblis-2R-Debug 0x140A26FF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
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
namespace dbg_140A27A80 {
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline bool sub_0000000140A27A80(void* pArg1, int nArg2)
{
    if (!pArg1)
    {
        return false;
    }
    if (nArg2 < 0 || nArg2 >= 6)
    {
        return false;
    }
    return UnitGetType((UNIT*)pArg1) == nArg2;
}

}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_140A27AE0 {
struct UNIT;

static __forceinline bool sub_0000000140A27AE0(UNIT* pArg1, int nArg2)
{
    if (!pArg1)
        return false;
    if (nArg2 < 0)
        return false;
    return (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId) == nArg2;
}

}
namespace dbg_140618EF0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};

struct MonsterData;

struct UNIT
{
    char _unk0x00[0x10];
    union
    {
        MonsterData* pMonsterData;
    } uTypeData;                              // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline MonsterData* UnitGetMonsterData(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != UNIT_MONSTER)
        return nullptr;
    UNIT* ptUnit = hUnit;
    return ptUnit->uTypeData.pMonsterData;
}
#undef BC_ASSERT
}
namespace dbg_140A80620 {
struct MonsterData
{
    char _unk0x00[0x1A];
    unsigned short nTypeFlag;               // 0x1A
};

struct UNIT;

static __forceinline MonsterData* UnitGetMonsterData(UNIT* a0) { return (MonsterData*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline bool MonsterUniqueTestFlag(UNIT* hMonster, unsigned short wFlag)
{
    MonsterData* ptMonsterData = UnitGetMonsterData(hMonster);
    if (!ptMonsterData)
        return false;
    if (ptMonsterData->nTypeFlag & wFlag)
        return true;
    return false;
}

}
namespace dbg_140A27CF0 {
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline bool MonsterUniqueTestFlag(void* a0, unsigned short a1) { return dbg_140A80620::MonsterUniqueTestFlag((dbg_140A80620::UNIT*)a0, (unsigned short)a1); }

static __forceinline unsigned char sub_0000000140A27CF0(UNIT* pArg1, UNIT* pArg2, unsigned int nArg3)
{
    if (!pArg1)
        return 0;
    UNIT* pLocal1 = pArg1;
    int nLocal2 = UnitGetType(pLocal1);
    if (nLocal2 == 3 || nLocal2 == 4)
        pLocal1 = pArg2;
    if (!pLocal1)
        return 0;
    nLocal2 = UnitGetType(pLocal1);
    if (nLocal2 != 1)
        return 0;
    if ((int)nArg3 < 0)
        return 0;
    return MonsterUniqueTestFlag(pLocal1, (unsigned short)nArg3);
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
namespace dbg_140A42620 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline int Call_sub_0000000140214DE0(unsigned char a0, int a1) { char* p = (char*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); if (!p) FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1); return *(short*)(p + 0x12E); }

static __forceinline int ITEMSGetType(void* hItem)
{
    D2_ASSERT(hItem);
    if (UnitGetType((UNIT*)hItem) != 4)
    {
        return 0;
    }
    return Call_sub_0000000140214DE0((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), (!hItem ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)hItem)->dwClassId));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A27D90 {
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int ITEMSGetType(void* a0) { return dbg_140A42620::ITEMSGetType((void*)a0); }

static __forceinline bool sub_0000000140A27D90(UNIT* pArg1, int nArg2)
{
    if (!pArg1)
        return false;
    if (UnitGetType(pArg1) != 4)
        return false;
    if (nArg2 <= 0)
        return false;
    return ITEMSGetType(pArg1) == nArg2;
}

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
    D2_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A3F7E0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    int n04;                                // 0x00
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int sub_0000000140A3F7E0(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 2;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 2;
    return ptItemData->n04;
}
#undef BC_ASSERT
}
namespace dbg_140A27E00 {
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int ITEMSGetType(void* a0) { return dbg_140A3F7E0::sub_0000000140A3F7E0((dbg_140A3F7E0::UNIT*)a0); }

static __forceinline bool sub_0000000140A27E00(UNIT* pArg1, int nArg2)
{
    if (!pArg1)
        return false;
    if (UnitGetType(pArg1) != 4)
        return false;
    if (nArg2 <= 0)
        return false;
    return ITEMSGetType(pArg1) == nArg2;
}

}
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_140A29810 {
struct sub_0000000140A29810_Object
{
    long long field;    // +0x0
};

static __forceinline bool sub_0000000140A29810(sub_0000000140A29810_Object* pObject)
{
    return pObject->field != 0;
}

}
namespace dbg_140A29850 {
static __forceinline long long sub_0000000140A29850(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140A27E70 {
struct Object_140A27E70;
struct Object_140A27E70_1;
struct UNIT;
struct Object_140A27E70_1
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void*);
};
struct Object_140A27E70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void*);
};

extern char g_0000000141D26198[];   // 0x0000000141D26198
// iblis: differs the parameters the caller really passes, and types of this unit
extern char g_0000000141D261A8[];   // 0x0000000141D261A8
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline bool sub_0000000140A29810(void* a0) { return dbg_140A29810::sub_0000000140A29810((dbg_140A29810::sub_0000000140A29810_Object*)a0); }
static __forceinline void* sub_0000000140A29850(void* a0) { return (void*)(unsigned long long)dbg_140A29850::sub_0000000140A29850((char*)a0); }

static __forceinline bool sub_0000000140A27E70(UNIT* pArg1, UNIT* pArg2, int nArg3)
{
    if (!pArg1)
        return false;
    if (nArg3 < 0 || nArg3 > 2)
        return false;
    UNIT* pLocal1 = pArg1;
    int nLocal2 = UnitGetType(pLocal1);
    if (nLocal2 == 3 || nLocal2 == 4)
        pLocal1 = pArg2;
    if (!pLocal1)
        return false;
    int nLocal3 = -1;
    if (sub_00000001409F3980(pLocal1, 0x4000000))
    {
        if (sub_0000000140A29810(g_0000000141D26198))
        {
            Object_140A27E70* pLocal4 = (Object_140A27E70*)sub_0000000140A29850(g_0000000141D26198);
            nLocal3 = pLocal4->Slot2(pLocal1);
        }
    }
    else if (sub_0000000140A29810(g_0000000141D261A8))
    {
        Object_140A27E70_1* pLocal5 = (Object_140A27E70_1*)sub_0000000140A29850(g_0000000141D261A8);
        nLocal3 = pLocal5->Slot2(pLocal1);
    }
    return nLocal3 == nArg3;
}

}
namespace dbg_140A27FD0 {
struct Object_140A27FD0;
struct Object_140A27FD0_1;
struct UNIT;
struct Object_140A27FD0_1
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Slot3(void*);
};
struct Object_140A27FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Slot3(void*);
};

extern char g_0000000141D26198[];   // 0x0000000141D26198
// iblis: differs the parameters the caller really passes, and types of this unit
extern char g_0000000141D261A8[];   // 0x0000000141D261A8
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline bool sub_0000000140A29810(void* a0) { return dbg_140A29810::sub_0000000140A29810((dbg_140A29810::sub_0000000140A29810_Object*)a0); }
static __forceinline void* sub_0000000140A29850(void* a0) { return (void*)(unsigned long long)dbg_140A29850::sub_0000000140A29850((char*)a0); }

static __forceinline unsigned char sub_0000000140A27FD0(UNIT* pArg1)
{
    if (!pArg1)
        return 0;
    bool bLocal1 = false;
    if (sub_00000001409F3980(pArg1, 0x4000000))
    {
        if (sub_0000000140A29810(g_0000000141D26198))
        {
            Object_140A27FD0* pLocal2 = (Object_140A27FD0*)sub_0000000140A29850(g_0000000141D26198);
            bLocal1 = pLocal2->Slot3(pArg1);
        }
    }
    else if (sub_0000000140A29810(g_0000000141D261A8))
    {
        Object_140A27FD0_1* pLocal3 = (Object_140A27FD0_1*)sub_0000000140A29850(g_0000000141D261A8);
        bLocal1 = pLocal3->Slot3(pArg1);
    }
    return bLocal1;
}

}
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline bool sub_0000000140A27A80(void* a0, int a1) { return dbg_140A27A80::sub_0000000140A27A80((void*)a0, a1); }
static __forceinline bool sub_0000000140A27AE0(void* a0, int a1) { return dbg_140A27AE0::sub_0000000140A27AE0((dbg_140A27AE0::UNIT*)a0, a1); }
struct D2UnitStrc;
bool sub_0000000140278F70(unsigned char, D2UnitStrc*, D2UnitStrc*);   // 0x0000000140278F70
static __forceinline bool Call_sub_0000000140278F70(unsigned char a0, void* a1, void* a2) { return (bool)sub_0000000140278F70((unsigned char)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2); }
static __forceinline unsigned char sub_0000000140A27CF0(void* a0, void* a1, unsigned int a2) { return (unsigned char)dbg_140A27CF0::sub_0000000140A27CF0((dbg_140A27CF0::UNIT*)a0, (dbg_140A27CF0::UNIT*)a1, (unsigned int)a2); }
static __forceinline bool sub_0000000140A27D90(void* a0, int a1) { return dbg_140A27D90::sub_0000000140A27D90((dbg_140A27D90::UNIT*)a0, a1); }
static __forceinline bool sub_0000000140A27E00(void* a0, int a1) { return dbg_140A27E00::sub_0000000140A27E00((dbg_140A27E00::UNIT*)a0, a1); }
static __forceinline bool sub_0000000140A27E70(void* a0, void* a1, int a2) { return dbg_140A27E70::sub_0000000140A27E70((dbg_140A27E70::UNIT*)a0, (dbg_140A27E70::UNIT*)a1, a2); }
static __forceinline unsigned char sub_0000000140A27FD0(UNIT* a0) { return (unsigned char)dbg_140A27FD0::sub_0000000140A27FD0((dbg_140A27FD0::UNIT*)a0); }

// 0x00000001402790E0
unsigned char sub_00000001402790E0(unsigned char nArg1, int nArg2, UNIT* pArg3, void* pArg4, int nArg5)
{
    switch (nArg2)
    {
    case 0:
        return sub_0000000140A27A80(pArg3, nArg5);
    case 1:
        return sub_0000000140A27AE0(pArg3, nArg5);
    case 2:
        return Call_sub_0000000140278F70(nArg1, pArg3, pArg4);
    case 3:
        return sub_0000000140A27CF0(pArg3, pArg4, nArg5);
    case 4:
        return sub_0000000140A27D90(pArg3, nArg5);
    case 5:
        return sub_0000000140A27E00(pArg3, nArg5);
    case 6:
        return sub_0000000140A27E70(pArg3, pArg4, nArg5);
    case 7:
        return sub_0000000140A27FD0(pArg3);
    }
    BC_ASSERT_ARGS(0, "false", "\"Unknown condition detected while evaluating.\"", sub_0000000140A28670, "Unknown condition detected while evaluating.", nArg2, nArg5);
    return 0;
}
