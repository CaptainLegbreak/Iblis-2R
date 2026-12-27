// The Debug build's source for this function (Iblis-2R-Debug 0x140855B50) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_140336310 {
static __forceinline void* sub_0000000140336310(char* pArg1)
{
    return *pArg1 ? (void*)strlen(pArg1) : nullptr;
}

}
namespace dbg_140387B90 {
struct LootFilterString;

static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }
void assign(LootFilterString*, char const*, unsigned long long);   // 0x00000001400648B0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_0000000140387B90(LootFilterString* pArg1, void* pArg2)
{
    assign(pArg1, (char const*)pArg2, (unsigned long long)sub_0000000140336310(pArg2));
    return pArg1;
}

}
namespace dbg_14084DA60 {
static __forceinline int SKILLDESC_GetETypeColor(int nEType)
{
    switch (nEType)
    {
    case 1:
        return 1;
    case 2:
        return 9;
    case 4:
        return 3;
    case 3:
        return 3;
    case 5:
        return 2;
    default:
        return 0;
    }
}

}
struct D2UnitStrc;
struct D2SkillStrc;
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
namespace dbg_140852360 {
int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
static __forceinline void Call_SKILLDESC_GetWeaponDamage(void* a0, void* a1, void* a2, void* a3, int a4, int a5, void* a6, int a7, void* a8, unsigned char a9) { SKILLDESC_GetWeaponDamage((D2UnitStrc*)a0, (int*)a1, (int*)a2, (int*)a3, a4, a5, (D2SkillStrc*)a6, a7, (D2UnitStrc*)a8); }
static __forceinline void Call_SKILLDESC_GetElementalDamage(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5) { SKILLDESC_GetElementalDamage((D2UnitStrc*)a0, (int*)a1, (int*)a2, (int*)a3, 0, (D2SkillStrc*)a5); }

static __forceinline void sub_0000000140852360(unsigned char nArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, int nArg6, int nArg7, void* pArg8, int nArg9, void* pArg10)
{
    Call_SKILLDESC_GetWeaponDamage(pArg2, pArg3, pArg4, pArg5, nArg6, nArg7, pArg8, nArg9, pArg10, 0);
    Call_SKILLDESC_GetElementalDamage(pArg2, pArg3, pArg4, pArg5, pArg10, pArg8);
}

}
namespace dbg_140852420 {
static __forceinline void sub_0000000140852360(unsigned char a0, void* a1, void* a2, void* a3, void* a4, int a5, int a6, void* a7, int a8, void* a9) { dbg_140852360::sub_0000000140852360((unsigned char)a0, (void*)a1, (void*)a2, (void*)a3, (void*)a4, a5, a6, (void*)a7, a8, (void*)a9); }

static __forceinline void sub_0000000140852420(unsigned char nArg1, void* pArg2, int* pArg3, int* pArg4, void* pArg5, int nArg6, void* pArg7, void* pArg8)
{
    if (nArg6 != 0)
    {
        int nLocal1 = 0;
        int nLocal2 = 0;
        sub_0000000140852360(nArg1, pArg2, &nLocal1, &nLocal2, pArg5, 0, 0, pArg7, 128, pArg8);
        *pArg3 = nLocal1 * nArg6 / 128 + *pArg3;
        *pArg4 = nLocal2 * nArg6 / 128 + *pArg4;
    }
}

}
namespace dbg_140852510 {
void sub_00000001401C0B90(char*, int, int);   // 0x00000001401C0B90

static __forceinline void sub_0000000140852510(int nArg1, int nArg2, void* pArg3)
{
    if (nArg1 >= nArg2)
    {
        nArg2 = nArg1 + 1;
    }
    sub_00000001401C0B90((char*)pArg3, nArg1, nArg2);
}

}
struct LootFilterString;
struct Object_140855B50;
struct Object_140855B50_1;
struct Object_140855B50_1
{
    char _unk0x00[0x20];
};
struct Object_140855B50
{
    short n00;                              // 0x00
    char _unk0x02[0x24A];
    unsigned char n24C;                     // 0x24C
    unsigned char n24D;                     // 0x24D
    char _unk0x24E[0x2];
    int n250;                               // 0x250
    int n254;                               // 0x254
    char _unk0x258[0x2C];
    unsigned char n284;                     // 0x284
};

static __forceinline void* sub_0000000140387B90(LootFilterString* a0, void* a1) { return (void*)dbg_140387B90::sub_0000000140387B90((dbg_140387B90::LootFilterString*)a0, (void*)a1); }
static __forceinline int sub_000000014084DA60(int a0) { return dbg_14084DA60::SKILLDESC_GetETypeColor(a0); }
static __forceinline void sub_0000000140852420(unsigned char a0, void* a1, int* a2, int* a3, void* a4, int a5, void* a6, void* a7) { dbg_140852420::sub_0000000140852420((unsigned char)a0, (void*)a1, (int*)a2, (int*)a3, (void*)a4, a5, (void*)a6, (void*)a7); }
static __forceinline void sub_0000000140852510(int a0, int a1, void* a2) { dbg_140852510::sub_0000000140852510(a0, a1, (void*)a2); }
struct Unit;
int sub_000000014024C5B0(unsigned char, Unit*, int, int, int);   // 0x000000014024C5B0
static __forceinline int Call_sub_000000014024C5B0(unsigned char a0, void* a1, int a2, int a3, int a4) { return (int)sub_000000014024C5B0((unsigned char)a0, (Unit*)a1, a2, a3, a4); }
struct Unit;
int SKILLS_GetMaxElemDamage(unsigned char, Unit*, int, int, int);   // 0x000000014024C840
static __forceinline int Call_SKILLS_GetMaxElemDamage(unsigned char a0, void* a1, int a2, int a3, int a4) { return (int)SKILLS_GetMaxElemDamage((unsigned char)a0, (Unit*)a1, a2, a3, a4); }

// 0x00000001401C77B0
void SKILLDESC_DrawElementalDamageLine(unsigned char nArg1, void* pArg2, void* pArg3, Object_140855B50* pArg4, int nArg5, LootFilterString* pArg6, void* pArg7, int* pArg8)
{
    if (!pArg3 || !pArg4)
        return;
    int nLocal1 = pArg4->n250 << pArg4->n24C;
    int nLocal2 = pArg4->n254 << pArg4->n24C;
    nLocal1 += Call_sub_000000014024C5B0(nArg1, pArg2, pArg4->n00, nArg5, 1);
    nLocal2 += Call_SKILLS_GetMaxElemDamage(nArg1, pArg2, pArg4->n00, nArg5, 1);
    int nLocal3 = pArg4->n24D;
    *pArg8 = sub_000000014084DA60(pArg4->n284);
    nLocal1 = nLocal1 * 3 * 25 >> 8;
    nLocal2 = nLocal2 * 3 * 25 >> 8;
    sub_0000000140852420(nArg1, pArg2, &nLocal1, &nLocal2, pArg8, nLocal3, pArg3, nullptr);
    Object_140855B50_1 tLocal4;
    sub_0000000140852510(nLocal1, nLocal2, &tLocal4);
    sub_0000000140387B90(pArg6, &tLocal4);
}
