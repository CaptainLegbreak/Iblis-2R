// The Debug build's source for this function (Iblis-2R-Debug 0x1408C9900) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
namespace dbg_140336270 {
struct Interface_1416D7770
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
static __forceinline void* Call_sub_0000000140B3AC60() { return (void*)sub_0000000140B3AC60(); }

static __forceinline void sub_0000000140336270(void* pArg1, void* pArg2)
{
    void* pLocal1 = Call_sub_0000000140B3AC60();
    ((Interface_1416D7770*)pLocal1)->vf4(pArg2);
}

}
namespace dbg_1403359D0 {
struct Object_1403359D0;
struct Object_1403359D0
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;                 // 0x10
};

static __forceinline void sub_0000000140336270(void* a0, void* a1) { dbg_140336270::sub_0000000140336270((void*)a0, (void*)a1); }

static __forceinline void sub_00000001403359D0(Object_1403359D0* pArg1)
{
    if (!(pArg1->n10 >> 63 & 1))
        sub_0000000140336270(pArg1, pArg1->p00);
}

}
namespace dbg_140335510 {
struct UNIT;

static __forceinline UNIT* sub_00000001403359D0(UNIT* a0) { dbg_1403359D0::sub_00000001403359D0((dbg_1403359D0::Object_1403359D0*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140335510(UNIT* pUnit)
{
    return sub_00000001403359D0(pUnit);
}

}
namespace dbg_140363840 {
static __forceinline long long sub_0000000140363840(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140367460 {
static __forceinline long long sub_0000000140367460(char* pThis)
{
    return *(long long*)(pThis + 16);
}

}
namespace dbg_14072B960 {
struct Object_14037AB60;
struct Object_14037AB60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void* Slot11();
};

static __forceinline void* sub_0000000140367460(void* a0) { return (void*)(unsigned long long)dbg_140367460::sub_0000000140367460((char*)a0); }
struct WidgetType;
WidgetType* sub_00000001401DB810();   // 0x00000001401DB810
static __forceinline void* Call_sub_00000001401DB810() { return (void*)sub_00000001401DB810(); }

static __forceinline void* sub_000000014072B960(Object_14037AB60* pArg1)
{
    if (pArg1)
    {
        void* pLocal1 = Call_sub_00000001401DB810();
        void* pLocal2 = pArg1->Slot11();
        while (pLocal2)
        {
            if (pLocal2 == pLocal1)
                return pArg1;
            pLocal2 = sub_0000000140367460(pLocal2);
        }
    }
    return nullptr;
}

}
namespace dbg_14072BAE0 {
static __forceinline void* sub_000000014072B960(void* a0) { return (void*)dbg_14072B960::sub_000000014072B960((dbg_14072B960::Object_14037AB60*)a0); }
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10*, char const*);   // 0x00000001405F7C10
static __forceinline void* Call_sub_00000001405F7C10(void* a0, void* a1) { return (void*)sub_00000001405F7C10((Object_00000001405F7C10*)a0, (char const*)a1); }

static __forceinline void* sub_000000014072BAE0(void* pArg1, void* pArg2)
{
    return sub_000000014072B960(Call_sub_00000001405F7C10(pArg1, pArg2));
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
namespace dbg_140A42160 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemTypesTxt;
struct UNIT;
struct D2ItemTypesTxt
{
    char _unk0x00[0xA];
    unsigned char n0A;                      // 0x0A
    unsigned char n0B;                      // 0x0B
};

struct ItemTypeRecord;
ItemTypeRecord* sub_0000000140226B90(unsigned char, int);   // 0x0000000140226B90
static __forceinline D2ItemTypesTxt* Call_sub_0000000140226B90(unsigned char a0, int a1) { return (D2ItemTypesTxt*)sub_0000000140226B90((unsigned char)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int ITEMSGetType(void* a0) { return dbg_140A42620::ITEMSGetType((void*)a0); }

static __forceinline void sub_0000000140A42160(UNIT* hItem, unsigned char* pArg2, unsigned char* pArg3)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
    {
        *pArg2 = 0;
        *pArg3 = 0;
        return;
    }
    int nLocal1 = ITEMSGetType(hItem);
    D2ItemTypesTxt* pLocal3 = Call_sub_0000000140226B90((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), nLocal1);
    if (!pLocal3)
    {
        *pArg2 = 0;
        *pArg3 = 0;
        return;
    }
    *pArg2 = pLocal3->n0A;
    *pArg3 = pLocal3->n0B;
}
#undef BC_ASSERT
}
struct Object_14088DC80_2;
struct Object_14088DC80_3;
struct Result_140335510;
struct UNIT;
struct Object_1408C9900;
struct Result_140335510
{
    __forceinline ~Result_140335510() { dbg_140335510::sub_0000000140335510((dbg_140335510::UNIT*)this); }
    void* _unk0x00;
    char _unk0x08[32];
};
struct Object_1408C9900
{
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    unsigned short _unk0x02;
};

static __forceinline void* sub_0000000140363840(const Result_140335510& a0) { return (void*)(unsigned long long)dbg_140363840::sub_0000000140363840((char*)&a0); }
static __forceinline void* sub_000000014072BAE0(void* a0, void* a1) { return (void*)dbg_14072BAE0::sub_000000014072BAE0((void*)a0, (void*)a1); }
void* sub_00000001401B10E0(Object_14088DC80_2*, Object_14088DC80_3*);   // 0x00000001401B10E0
// iblis: differs the debug build's source gives it this prototype
Result_140335510 sub_00000001401D7500(int);   // 0x00000001401D7500
static __forceinline void sub_0000000140A42160(UNIT* a0, unsigned char* a1, unsigned char* a2) { dbg_140A42160::sub_0000000140A42160((dbg_140A42160::UNIT*)a0, (unsigned char*)a1, (unsigned char*)a2); }

// 0x00000001401E4920
bool sub_00000001401E4920(void* pArg1, void* pArg2)
{
    bool nLocal1 = 0;
    if (pArg2)
    {
        void* pLocal2 = sub_000000014072BAE0(pArg2, (void*)"grid");
        if (pLocal2)
        {
            void* pLocal3 = sub_00000001401B10E0((Object_14088DC80_2*)pLocal2, 0);
            if (pLocal3)
            {
                Object_1408C9900 tLocal4;
                sub_0000000140A42160((UNIT*)pLocal3, (unsigned char*)(&tLocal4), &tLocal4.n01);
                nLocal1 = sub_0000000140363840(sub_00000001401D7500(tLocal4.n00)) > (void*)0 || sub_0000000140363840(sub_00000001401D7500(tLocal4.n01)) > (void*)0;
            }
        }
    }
    return (bool)nLocal1;
}
