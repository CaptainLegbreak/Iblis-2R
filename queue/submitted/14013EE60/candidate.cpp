// The Debug build's source for this function (Iblis-2R-Debug 0x140552C60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
struct D2AssertSite;
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_140A7B640 {
static __forceinline void* sub_0000000140A7B640(void* pValue)
{
    return pValue;
}

}
namespace dbg_140A6A120 {
struct Object_140A6A120;
struct Object_140A6A120_1;
struct Object_140A6A120_1
{
    char _unk0x00[0x4];
};
struct Object_140A6A120
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    Object_140A6A120_1 t08;                 // 0x08
    int n0C;                                // 0x0C
};

static __forceinline void* sub_0000000140A7B640(void* a0) { return (void*)dbg_140A7B640::sub_0000000140A7B640((void*)a0); }

static __forceinline void* sub_0000000140A6A120(Object_140A6A120* pArg1, int nArg2, int nArg3)
{
    pArg1->n00 = 0;
    pArg1->n04 = nArg2;
    pArg1->t08 = *(Object_140A6A120_1*)sub_0000000140A7B640(&nArg3);
    pArg1->n0C = 0;
    return pArg1;
}

}
#define BC_VERIFY_WITH(expr, text, message, report, ...) ((bool)(expr))
#define BC_VERIFY_VALUE_WITH(expr, text, message, report, ...) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
struct VerifySite { const char* szFile; int nLine; const char* szMessage; const char* szTitle; const char* szExpression; unsigned char nKind; };

struct D2AssertSite;
struct D2ItemSpotStrc;
struct Object_1409F4B40;
struct D2InventoryStrc;
struct UNIT;
struct Object_140552C60;
struct Object_140552C60_1;
struct Object_140552C60_2;
struct Object_140552C60_2;
struct Object_140552C60
{
    unsigned short n00;                 // 0x00
    unsigned short n02;                 // 0x02
};
struct Object_140552C60_1
{
    unsigned short n00;                 // 0x00
    char _unk0x02[0x2];
    unsigned short n04;                 // 0x04
};
struct Object_140552C60_2
{
    Object_140552C60_2() = default;
    Object_140552C60_2(int, int, int);
    void* _unk0x00[2];
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
struct Unit;
struct Inventory;
void sub_000000014013F170(Unit*, Inventory*, int);   // 0x000000014013F170
static __forceinline void Call_sub_000000014013F170(UNIT* a0, void* a1, int a2) { sub_000000014013F170((Unit*)a0, (Inventory*)a1, a2); }
bool sub_00000001405581D0(D2AssertSite*, const char*);
bool sub_000000014015D510(UNIT*, D2InventoryStrc*, UNIT*, Object_140552C60_2);   // 0x000000014015D510
// iblis: differs the debug build's source gives it this prototype
void sub_000000014015E490();   // 0x000000014015E490
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline void* Call_sub_0000000140236970(Object_1409F4B40* a0, void* a1, int a2) { return (void*)sub_0000000140236970((Unit*)a0); }
static __forceinline Object_140552C60_2 sub_0000000140A6A120(int a0, Object_140552C60 a1) { alignas(16) char b_[sizeof(Object_140552C60_2)]; dbg_140A6A120::sub_0000000140A6A120((dbg_140A6A120::Object_140A6A120*)b_, a0, *(int*)&a1); return (Object_140552C60_2&&)b_; }

// 0x000000014013EE60
void sub_000000014013EE60(void* pArg1, unsigned char nArg2, Object_140552C60_1* pArg3)
{
    void* pLocal1 = Call_sub_000000014006B290(sub_0000000140367E00());
    if (pLocal1 && BC_VERIFY_VALUE_WITH(pArg1, "item", "\"An item must be given to insert into a grid\"", sub_00000001405581D0, "An item must be given to insert into a grid"))
    {
        void* pLocal2 = Call_sub_0000000140236970((Object_1409F4B40*)pLocal1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\Widgets\\InventoryItemManager.cpp", 0x724);
        sub_000000014015D510((UNIT*)pLocal1, (D2InventoryStrc*)pLocal2, (UNIT*)pArg1, sub_0000000140A6A120(nArg2, Object_140552C60{ (unsigned short)pArg3->n00, (unsigned short)pArg3->n04 }));
        Call_sub_000000014013F170((UNIT*)pArg1, pLocal2, 0);
        if (nArg2 == 2)
        {
            sub_000000014015E490();
        }
    }
}
