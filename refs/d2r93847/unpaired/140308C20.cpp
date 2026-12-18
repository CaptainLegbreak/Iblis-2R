// Adapted from Iblis-Codex DATATBLS_GetUnitDebugName (1.14d) and D2MOO's DataTbls.cpp (MIT).
#line 1 "D2Common\\src\\DataTbls\\DataTbls.cpp"
struct D2UnitStrc;

void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
// iblis: differs the count is a sign-extended size and the source a narrow string here
int sub_0000000140080DA0(char* szDest, unsigned long long nCount, const char* szFormat, ...);    // 0x0000000140080DA0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void DATATBLS_GetItemDebugName(unsigned char nDataSet, char* szBuffer, int nLength, int nClassId);   // 0x000000014030E480
void DATATBLS_GetMonsterDebugName(unsigned char nDataSet, char* szBuffer, int nLength, int nClassId);   // 0x000000014030E510
void DATATBLS_GetObjectDebugName(unsigned char nDataSet, char* szBuffer, int nLength, int nClassId);   // 0x000000014030E590
void DATATBLS_GetPlayerClassDebugName(unsigned char nDataSet, char* szBuffer, int nLength, int nClassId);   // 0x000000014030E610

// 0x0000000140308C20
char* DATATBLS_GetUnitDebugName(unsigned char nDataSet, D2UnitStrc* pUnit, char* szBuffer, int nLength)
{
    szBuffer[0] = 0;
    if (!pUnit)
    {
        sub_0000000141227840(szBuffer, nLength, "nullptr Unit");
        return szBuffer;
    }

    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        DATATBLS_GetPlayerClassDebugName(nDataSet, szBuffer, nLength, UNITS_GetUnitClassId(pUnit, __FILE__, 0x734));
        break;
    case 1:
        DATATBLS_GetMonsterDebugName(nDataSet, szBuffer, nLength, UNITS_GetUnitClassId(pUnit, __FILE__, 0x737));
        break;
    case 2:
        DATATBLS_GetObjectDebugName(nDataSet, szBuffer, nLength, UNITS_GetUnitClassId(pUnit, __FILE__, 0x73A));
        break;
    case 3:
    {
        const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, 0x73D);
        if (nLength > 0)
        {
            sub_0000000140080DA0(szBuffer, nLength, "missile %d", nClassId);
        }
        break;
    }
    case 4:
        DATATBLS_GetItemDebugName(nDataSet, szBuffer, nLength, UNITS_GetUnitClassId(pUnit, __FILE__, 0x740));
        break;
    default:
        sub_0000000141227840(szBuffer, nLength, "Invalid Unit");
        break;
    }
    return szBuffer;
}
