// 0x000000014047EE30: scales a damage record by a skill's distance falloff: a bonus (param / 100) from the skill
// record that fades linearly to nothing between sqrt(5) and the skill's computed radius.
union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);
inline float Root(float value) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value))); }
typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char pad000[0x84];
    int nCalc;                              // 0x84
    char pad088[0x1CC - 0x88];
    int nParam1;                            // 0x1CC
    int nParam2;                            // 0x1D0
};
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1610

struct Path_14047EE30 { unsigned short fractionX, x, fractionY, y; };
struct StaticPath_14047EE30 { char gap[0x10]; int x, y; };
struct D2UnitStrc
{
    int type;
    char pad04[0x34];
    union { Path_14047EE30* path; StaticPath_14047EE30* staticPath; };   // 0x38
    char pad40[0x1BD - 0x40];
    unsigned char tableIndex;               // 0x1BD
};
inline int X(D2UnitStrc* u) { switch (u->type) { case 2: case 4: case 5: return u->staticPath->x; default: if (u->path) return u->path->x; return 0; } }
inline int Y(D2UnitStrc* u) { switch (u->type) { case 2: case 4: case 5: return u->staticPath->y; default: if (u->path) return u->path->y; return 0; } }

struct Game { char pad[0x106]; unsigned char version; };

struct Damage_14047EE30
{
    char pad00[0x18];
    int nPhysMin;                           // 0x18
    char pad1C[0x04];
    int nFire;                              // 0x20
    int nLight;                             // 0x24
    char pad28[0x04];
    int nMagic;                             // 0x2C
    int nCold;                              // 0x30
    int nPoison;                            // 0x34
    int nLife;                              // 0x38
};

static __forceinline int Scale(int nValue, float fFactor)
{
    return (int)((float)nValue * fFactor);
}

// 0x000000014047EE30
void sub_000000014047EE30(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nLevel, Damage_14047EE30* pDamage)
{
    Record_1401B7560* pRecord = sub_000000014006CD90(pUnit ? pUnit->tableIndex : 0, nSkillId);
    const int* pParam;
    switch (nSkillId)
    {
    case 0x66:
    case 0x72:
    case 0x76:
    case 0x16D:
    case 0x170:
    case 0x171:
        pParam = &pRecord->nParam1;
        break;
    case 0x77:
        pParam = &pRecord->nParam2;
        break;
    default:
        return;
    }
    float fBonus = (float)*pParam / 100.0f;
    const int nUnitX = X(pUnit);
    const int nUnitY = Y(pUnit);
    const int nTargetX = X(pTarget);
    const int nTargetY = Y(pTarget);
    const int nDX = nTargetX - nUnitX;
    const int nDY = nTargetY - nUnitY;
    const int nDistSq = nDY * nDY + nDX * nDX;
    const int nRadius = sub_00000001402C1610(pGame->version, reinterpret_cast<Object_1402019A0*>(pUnit), pRecord->nCalc, nSkillId, nLevel);
    if (nRadius * nRadius <= 5)
        fBonus = 0.0f;
    else if (nDistSq > 5)
    {
        const float fMin = Root(5.0f);
        const float t = (Root((float)nDistSq) - fMin) / ((float)nRadius - fMin);
        fBonus = (1.0f - t) * fBonus + t * 0.0f;
    }
    const float fFactor = fBonus + 1.0f;
    pDamage->nPhysMin = Scale(pDamage->nPhysMin, fFactor);
    pDamage->nFire = Scale(pDamage->nFire, fFactor);
    pDamage->nLight = Scale(pDamage->nLight, fFactor);
    pDamage->nMagic = Scale(pDamage->nMagic, fFactor);
    pDamage->nCold = Scale(pDamage->nCold, fFactor);
    pDamage->nPoison = Scale(pDamage->nPoison, fFactor);
    pDamage->nLife = Scale(pDamage->nLife, fFactor);
}
