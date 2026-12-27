// The Debug build's source for this function (Iblis-2R-Debug 0x140852120) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140851580 {
struct D2InventoryStrc;
struct UNIT;

struct D2UnitStrc;
struct D2SkillStrc;
void SKILLDESC_GetAttackRatingValues(D2UnitStrc*, int*, int*, int, D2SkillStrc*, D2UnitStrc*);   // 0x00000001401C3490
static __forceinline void Call_SKILLDESC_GetAttackRatingValues(void* a0, void* a1, void* a2, int a3, void* a4, void* a5) { SKILLDESC_GetAttackRatingValues((D2UnitStrc*)a0, (int*)a1, (int*)a2, a3, (D2SkillStrc*)a4, (D2UnitStrc*)a5); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
struct Unit;
struct Inventory;
Unit* sub_000000014023FBB0(Inventory*);   // 0x000000014023FBB0
static __forceinline void* Call_sub_000000014023FBB0(void* a0) { return (void*)sub_000000014023FBB0((Inventory*)a0); }

static __forceinline void sub_0000000140851580(unsigned char nArg1, UNIT* pArg2, void* pArg3, void* pArg4, int nArg5, int* pArg6, int* pArg7)
{
    D2InventoryStrc* pLocal1 = Call_sub_0000000140236970(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\SkillDesc.cpp", 0x4E0);
    void* pLocal2 = nullptr;
    if (pLocal1)
        pLocal2 = Call_sub_000000014023FBB0(pLocal1);
    *pArg6 = 0;
    *pArg7 = 0;
    Call_SKILLDESC_GetAttackRatingValues(pArg2, pArg6, pArg7, nArg5, pArg3, pLocal2);
}

}
namespace dbg_140851520 {
struct UNIT;

struct D2UnitStrc;
struct D2SkillStrc;
void SKILLDESC_GetAttackRatingValues(D2UnitStrc*, int*, int*, int, D2SkillStrc*, D2UnitStrc*);   // 0x00000001401C3490
static __forceinline void Call_SKILLDESC_GetAttackRatingValues(UNIT* a0, int* a1, int* a2, int a3, void* a4, void* a5) { SKILLDESC_GetAttackRatingValues((D2UnitStrc*)a0, (int*)a1, (int*)a2, a3, (D2SkillStrc*)a4, (D2UnitStrc*)a5); }

static __forceinline void SKILLDESC_AttackRatingCallback(unsigned char nArg1, void* pArg2, void* pArg3, void* pArg4, void*, void*, int nArg7, void* pArg8, void*, void* pArg10)
{
    Call_SKILLDESC_GetAttackRatingValues((UNIT*)pArg2, (int*)pArg3, (int*)pArg4, nArg7, pArg8, pArg10);
}

}
namespace dbg_140852080 {
struct UNIT;

static __forceinline void SKILLDESC_AttackRatingCallback(unsigned char a0, void* a1, void* a2, void* a3, void* a4, void* a5, int a6, void* a7, void* a8, void* a9) { dbg_140851520::SKILLDESC_AttackRatingCallback((unsigned char)a0, (void*)a1, (void*)a2, (void*)a3, (void*)a4, (void*)a5, a6, (void*)a7, (void*)a8, (void*)a9); }
bool sub_00000001401C3F50(unsigned char, UNIT*, int*, int*, void*, int*, int*, void*, void*, void(*)(bool,void*,void*,void*,void*,int,int,void*,int,void*), int, int);   // 0x00000001401C3F50
// iblis: differs the debug build's source gives it this prototype

static __forceinline bool SKILLDESC_AttackRatingForEachWeapon(unsigned char nArg1, void* pArg2, void* pArg3, void* pArg4, int nArg5, void* pArg6, void* pArg7, void* pArg8, void* pArg9)
{
    return sub_00000001401C3F50(nArg1, (UNIT*)pArg2, (int*)pArg6, (int*)pArg7, 0, (int*)pArg8, (int*)pArg9, 0, pArg3, (void(*)(bool,void*,void*,void*,void*,int,int,void*,int,void*))SKILLDESC_AttackRatingCallback, 0, nArg5);
}

}
struct UNIT;

static __forceinline void sub_0000000140851580(unsigned char a0, UNIT* a1, void* a2, void* a3, int a4, int* a5, int* a6, void* a7, void* a8) { dbg_140851580::sub_0000000140851580((unsigned char)a0, (dbg_140851580::UNIT*)a1, (void*)a2, (void*)a3, a4, (int*)a5, (int*)a6); }
static __forceinline bool SKILLDESC_AttackRatingForEachWeapon(unsigned char a0, void* a1, void* a2, void* a3, int a4, void* a5, void* a6, void* a7, void* a8) { return dbg_140852080::SKILLDESC_AttackRatingForEachWeapon((unsigned char)a0, (void*)a1, (void*)a2, (void*)a3, a4, (void*)a5, (void*)a6, (void*)a7, (void*)a8); }
struct Unit_14023D4E0;
bool sub_000000014023D4E0(Unit_14023D4E0*);   // 0x000000014023D4E0
static __forceinline bool Call_sub_000000014023D4E0(void* a0) { return (bool)sub_000000014023D4E0((Unit_14023D4E0*)a0); }

// 0x00000001401C4230
void SKILLDESC_DescAttackRating(unsigned char nArg1, void* pArg2, void* pArg3, void* pArg4, int nArg5, void* pArg6, void* pArg7, void* pArg8, void* pArg9)
{
    if (Call_sub_000000014023D4E0(pArg2))
    {
        SKILLDESC_AttackRatingForEachWeapon(nArg1, pArg2, pArg3, pArg4, nArg5, pArg6, pArg7, pArg8, pArg9);
        return;
    }
    sub_0000000140851580(nArg1, (UNIT*)pArg2, pArg3, pArg4, nArg5, (int*)pArg6, (int*)pArg7, pArg8, pArg9);
}
