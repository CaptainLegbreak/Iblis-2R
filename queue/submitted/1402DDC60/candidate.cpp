// The Debug build's source for this function (Iblis-2R-Debug 0x140C0C980) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long lSeed = 0x6AC690C5ull * pArg1->n00 + pArg1->n04;
    pArg1->n04 = (unsigned int)(lSeed >> 32);
    pArg1->n00 = (unsigned int)lSeed;
    return pArg1->n00;
}

}
namespace dbg_140491090 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_0000000140491090(D2SeedStrc* pArg1, int nArg2)
{
    if (nArg2 <= 0)
        return 0;
    if ((static_cast<unsigned int>(nArg2) - 1) & nArg2)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    return SEED_RollRandomNumber(pArg1) & (nArg2 - 1);
}

}
namespace dbg_140A20210 {
static __forceinline int sub_0000000140491090(void* a0, unsigned int a1) { return (int)dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, (int)a1); }

static __forceinline int sub_0000000140A20210(void* pArg1, int nArg2)
{
    return (int)sub_0000000140491090(pArg1, nArg2);
}

}
struct Object_140C0C980;
struct Object_140C0C980
{
    char _unk0x00[0x10C];
    unsigned char n10C;                     // 0x10C
    unsigned char n10D;                     // 0x10D
    char _unk0x10E[0x20];
    short n12E;                             // 0x12E
    char _unk0x130[0xA];
    unsigned char n13A;                     // 0x13A
    char _unk0x13B[0x8];
    unsigned char n143;                     // 0x143
};

unsigned char DATATBLS_GetActFromLevel(unsigned char, int);   // 0x0000000140212520
static __forceinline unsigned char Call_DATATBLS_GetActFromLevel(unsigned char a0, int a1) { return DATATBLS_GetActFromLevel((unsigned char)a0, a1); }
static __forceinline int sub_0000000140A20210(void* a0, int a1) { return (int)dbg_140A20210::sub_0000000140A20210((void*)a0, a1); }

// 0x00000001402DDC60
int sub_00000001402DDC60(unsigned char nArg1, void* pArg2, Object_140C0C980* pArg3, int nArg4, int nArg5, int nArg6)
{
    if (nArg4 <= 0)
        nArg4 = 1;
    if (pArg3->n143 > 0 && !pArg3->n13A && pArg3->n10D <= nArg4)
    {
        if (nArg6 == 0)
        {
            unsigned char bLocal1 = Call_DATATBLS_GetActFromLevel(nArg1, nArg4);
            int nLocal2 = pArg3->n10C - bLocal1;
            if (nLocal2 > 0 && sub_0000000140A20210(pArg2, nLocal2))
                return 0;
        }
        if (nArg5 != -1 && pArg3->n12E != nArg5)
            return 0;
        return 1;
    }
    return 0;
}
