struct D2DetailedAssertSite { const char* szFile; int nLine; const char* szExpression; const char* szTitle; const char* szDetails; };
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
void __debugbreak();
#pragma intrinsic(__debugbreak)

struct D2MissileState
{
    int nState[4];
};
struct D2MissileDataStrc
{
    unsigned char pad0000[0x50];
    D2MissileState tState;
};
struct D2UnitStrc
{
    unsigned char pad0000[0x10];
    D2MissileDataStrc* pMissileData;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x00000001403BD720
void sub_00000001403BD720(D2UnitStrc* pMissile, const D2MissileState* pState)
{
    if (!pMissile || UNITS_GetUnitType(pMissile) != 3)
    {
        if ([](...) -> bool {
#line 3562 "D2Common\\src\\Units\\Missile.cpp"
            static D2DetailedAssertSite site = {__FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: hMissile && UnitGetType(hMissile) == UNIT_MISSILE"};
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
    if (pMissile && UNITS_GetUnitType(pMissile) == 3)
    {
        auto* pData = pMissile->pMissileData;
        if (!pData)
        {
            if ([](...) -> bool {
#line 3570 "D2Common\\src\\Units\\Missile.cpp"
                static D2DetailedAssertSite site = {__FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptMissileData"};
                return D2_ReportDetailedAssert(&site);
            }())
            {
                __debugbreak();
                return;
            }
        }
        else
        {
            pData->tState = *pState;
        }
    }
}

