// 0x00000001401446C0  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): the player's position (precise path coordinates / 65536 for moving units, the
// static position otherwise) and the unit direction towards the controller slot's target: when the slot's aim
// vector (+4/+8) is zero the unit's own facing (0x140349EF0), else the normalised vector to the target position
// 0x140143960 picks. Controller slots as in verified 0x1401493A0.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2DynamicPathStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2ControllerSlotStrc
{
    unsigned char _unk0x00[0x4];
    float fAimX;                                     // +0x04
    float fAimY;                                     // +0x08
    unsigned char aTarget[0xAC];                     // +0x0C, read by 0x140143960
};

struct D2ControllerSlotArray
{
    D2ControllerSlotStrc aSlots[8];

    __forceinline D2ControllerSlotStrc& operator[](Size n)
    {
        if (!(n < 8))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 8;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aSlots[n];
    }
};

struct ControllerManager
{
    unsigned char _unk0x0000[0x1950];
    D2ControllerSlotArray tSlots;                    // +0x1950
};

struct D2Vector2Strc
{
    float fX;                                        // +0x00
    float fY;                                        // +0x04
};

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; } __m128;
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);

unsigned int sub_000000014009A820(D2UnitStrc* pUnit);   // 0x000000014009A820
// iblis: differs the slot index is unsigned (this caller zero-extends it for the array index)
int PATH_GetPrecisionX(const D2DynamicPathStrc* pPath); // 0x00000001402EF880
int PATH_GetPrecisionY(const D2DynamicPathStrc* pPath); // 0x00000001403419F0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
void sub_0000000140349EF0(D2UnitStrc* pUnit, D2Vector2Strc* pDirection);   // 0x0000000140349EF0
void sub_0000000140143960(ControllerManager* pManager, D2UnitStrc* pUnit, unsigned char* pSlotData, int* pX, int* pY);   // 0x0000000140143960

inline unsigned int CONTROLLER_GetUnitX(D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline unsigned int CONTROLLER_GetUnitY(D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

inline void CONTROLLER_GetUnitPosition(D2UnitStrc* pUnit, D2Vector2Strc* pPosition)
{
#line 1767 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        pPosition->fX = static_cast<float>(CONTROLLER_GetUnitX(pUnit));
        pPosition->fY = static_cast<float>(CONTROLLER_GetUnitY(pUnit));
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pPosition->fX = PATH_GetPrecisionX(pUnit->pDynamicPath) * (1.0f / 65536.0f);
            pPosition->fY = PATH_GetPrecisionY(pUnit->pDynamicPath) * (1.0f / 65536.0f);
        }
        break;
    }
}

// 0x00000001401446C0
void sub_00000001401446C0(ControllerManager* pManager, D2UnitStrc* pUnit, D2Vector2Strc* pPosition, D2Vector2Strc* pDirection)
{
    int nTargetX = 0;
    int nTargetY = 0;
    D2ControllerSlotStrc& tSlot = pManager->tSlots[sub_000000014009A820(pUnit)];
    CONTROLLER_GetUnitPosition(pUnit, pPosition);
    if (tSlot.fAimX == 0.0f || tSlot.fAimY == 0.0f)
    {
        sub_0000000140349EF0(pUnit, pDirection);
        return;
    }

    sub_0000000140143960(pManager, pUnit, tSlot.aTarget, &nTargetX, &nTargetY);
    pDirection->fX = static_cast<float>(nTargetX) - pPosition->fX;
    pDirection->fY = static_cast<float>(nTargetY) - pPosition->fY;
    const float fXX = pDirection->fX * pDirection->fX;
    const float fYY = pDirection->fY * pDirection->fY;
    const float fLengthSquared = fXX + fYY;
    const float fInverse = 1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fLengthSquared)));
    const D2Vector2Strc tNormalised = { pDirection->fX * fInverse, pDirection->fY * fInverse };
    *pDirection = tNormalised;
}
