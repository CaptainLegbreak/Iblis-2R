// 0x00000001403B4A90  D2Common\src\DataTbls\SharedBBE.cpp
// MISSILE_EvaluateMissileFormula, after Iblis-Codex (1.14d 0x0064B7C0): runs a missiles calc through D2R's expression
// VM (0x140A234B0) with the missile function table (9 entries at 0x141D09C50), a callback for the missile codes
// (0x1403B5540) and an evaluation context whose vtable (0x141D0AEC0) has the same code lookup and a pass-through.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

struct D2CalcCodeVector
{
    unsigned char* pData;                            // +0x00
    Size nSize;                                      // +0x08

    __forceinline unsigned char& operator[](Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTablesStrc
{
    unsigned char pad0x000[0x188];
    D2CalcCodeVector tMissCode;                      // +0x188
};

struct D2CalcFunctionStrc
{
    void* pFunction;                                 // +0x00
    Size nArgs;                                      // +0x08
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403B9DC0(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned char nCode, int nMissileId, int nLevel);   // 0x00000001403B9DC0
extern const D2CalcFunctionStrc g_0000000141D09C50[];   // 0x0000000141D09C50

struct D2MissileCalcStrc
{
    virtual int GetCode(unsigned char nDataSet, unsigned char nCode);
    virtual int PassThrough(void* pUnused, int nValue);

    D2UnitStrc* pUnit08;                             // +0x08 the missile
    D2UnitStrc* pUnit10;                             // +0x10 the owner
    D2UnitStrc* pUnit18;                             // +0x18 the owner
    D2UnitStrc* pUnit20;                             // +0x20 the missile
    D2UnitStrc* pUnit28;                             // +0x28 the owner
    D2UnitStrc* pOwner;                              // +0x30
    D2UnitStrc* pUnit38;                             // +0x38 the owner
    int nLevel40;                                    // +0x40
    bool bFlag44;                                    // +0x44
    D2UnitStrc* pMissile;                            // +0x48
    int nMissileId;                                  // +0x50
    int nLevel;                                      // +0x54
};

int sub_0000000140A234B0(unsigned char nDataSet, const unsigned char* pCode, int nSize, int (*pfnCallback)(unsigned char, unsigned char, void*), const D2CalcFunctionStrc* pFunctions, int nFunctions, void* pContext);   // 0x0000000140A234B0

// 0x00000001403B4760
int D2MissileCalcStrc::GetCode(unsigned char nDataSet, unsigned char nCode)
{
    return sub_00000001403B9DC0(nDataSet, pMissile, pOwner, nCode, nMissileId, nLevel);
}

// 0x00000001403B4750
int D2MissileCalcStrc::PassThrough(void* pUnused, int nValue)
{
    return nValue;
}

// 0x00000001403B5540
static int sub_00000001403B5540(unsigned char nDataSet, unsigned char nCode, void* pData)
{
    if (!pData)
    {
        if ([](...) -> bool
        {
#line 885 "D2Common\\src\\DataTbls\\SharedBBE.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: pData" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return 0;
    }

    D2MissileCalcStrc* pCalc = static_cast<D2MissileCalcStrc*>(pData);
    const int nLevel = pCalc->nLevel;
    const int nMissileId = pCalc->nMissileId;
    return sub_00000001403B9DC0(nDataSet, pCalc->pMissile, pCalc->pOwner, nCode, nMissileId, nLevel);
}

// 0x00000001403B4A90
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel)
{
    const D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nDataSet);
    if (nCalc >= pDataTables->tMissCode.nSize)
    {
        return 0;
    }

    if (pMissile)
    {
        if (UNITS_GetUnitType(pMissile) != 3)
        {
            return 0;
        }

        if (nMissileId <= -1)
        {
#line 925 "D2Common\\src\\DataTbls\\SharedBBE.cpp"
            nMissileId = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
        }

        if (nLevel < 0)
        {
            nLevel = sub_00000001403BB470(pMissile);
        }
    }

    D2MissileCalcStrc tCalc;
    tCalc.pMissile = pMissile;
    tCalc.nLevel = nLevel;
    tCalc.pUnit08 = pMissile;
    tCalc.pUnit20 = pMissile;
    tCalc.nLevel40 = nLevel;
    tCalc.bFlag44 = false;
    tCalc.nMissileId = nMissileId;
    tCalc.pUnit18 = pOwner;
    tCalc.pUnit28 = pOwner;
    tCalc.pOwner = pOwner;
    tCalc.pUnit10 = pOwner;
    tCalc.pUnit38 = pOwner;

    const int nSize = NarrowCast<int>(pDataTables->tMissCode.nSize - nCalc);
    return sub_0000000140A234B0(nDataSet, &const_cast<D2CalcCodeVector&>(pDataTables->tMissCode)[nCalc], nSize, sub_00000001403B5540, g_0000000141D09C50, 9, &tCalc);
}
