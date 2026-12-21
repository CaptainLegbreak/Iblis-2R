// Ported from D2R 93847 0x000000014035FF20 by tools/port93847.py (pair: anchored order, medium). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140075FF0, 0x00000001400D7E70, 0x0000000140313EF0
// INLINE? 0x0000000140075FF0 has no pair here, and 93847 verified it: refs/d2r93847/inline/140075FF0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140313EF0 has no pair here, and 93847 verified it: refs/d2r93847/inline/140313EF0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// WARNING: a hand-written assert record (D2DetailedAssertSite / D2_Report*, a BC_ASSERT): the retail build compiles BC_ASSERT out entirely, so delete the whole check (0x140097090 matched that way).
// 0x00000001402FFDD0  D2Common\src\DataTbls\Conditions.cpp
// Scratch candidate, not compiled. Category 1 resolves a unit class token in lookup order.
struct D2DataTables;
struct D2ItemCodeMap;
struct D2TxtLinkStrc;

struct D2ConditionLinkerView
{
    unsigned char pad0000[0x018];
    const D2ItemCodeMap* hPlayerClassCodeIdx;            // +0x018
    unsigned char pad0020[0x220 - 0x020];
    const D2ItemCodeMap* hItemIdx;                       // +0x220
    unsigned char pad0228[0xF70 - 0x228];
    D2TxtLinkStrc* hMonsterStatsIdx;                     // +0xF70
    unsigned char pad0F78[0x1138 - 0xF78];
    D2TxtLinkStrc* hMissileStatsIdx;                      // +0x1138
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0xUNPAIRED_0000000140075FF0
bool sub_00000001400D7E70(D2DetailedAssertSite* pSite, const char* szMessage, const char** pszToken);   // 0xUNPAIRED_00000001400D7E70
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x00000001401B75D0
int DATATBLS_GetItemIndexFromCode(unsigned char nDataSet, unsigned int nCode);   // 0xUNPAIRED_0000000140313EF0
// iblis: differs This caller zero-extends the data-set byte at the item lookup (movzx ecx, dil at +0x1F9). The registered unsigned-int argument instead emits mov ecx, edi and adds an extension before the initial getter. Accepted callers 0x1401BF100, 0x1401BF1A0 and 0x1401BF2E0 also declare a byte data set.
int FindItemCodeIndex(const D2ItemCodeMap* pMap, unsigned int nCode, int nFlags);   // 0x00000001407D2F30
int sub_00000001407D3200(D2TxtLinkStrc* pLinker, const char* szCode, int nArg);   // 0x00000001407D3200

extern "C" unsigned long long strlen(const char*);

#define CONDITIONS_ASSERT(expr) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " #expr }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

static __forceinline unsigned int PackConditionCode(const char* szCode)
{
    union
    {
        char szOut[4];
        unsigned int nCode;
    } tCode;

    if (!szCode[0])
    {
        tCode.szOut[0] = ' ';
        tCode.szOut[1] = ' ';
        tCode.szOut[2] = ' ';
        tCode.szOut[3] = ' ';
    }
    else
    {
        tCode.szOut[0] = szCode[0];
        if (!szCode[1])
        {
            tCode.szOut[1] = ' ';
            tCode.szOut[2] = ' ';
            tCode.szOut[3] = ' ';
        }
        else
        {
            tCode.szOut[1] = szCode[1];
            if (!szCode[2])
            {
                tCode.szOut[2] = ' ';
                tCode.szOut[3] = ' ';
            }
            else
            {
                tCode.szOut[2] = szCode[2];
                if (!szCode[3])
                {
                    tCode.szOut[3] = ' ';
                }
                else
                {
                    tCode.szOut[3] = szCode[3];
                }
            }
        }
    }
    return tCode.nCode;
}

// 0x00000001402FFDD0
int sub_00000001402FFDD0_ResolveUnitClass(unsigned char nDataFlag, const char* szToken, int* pKind)
{
    *pKind = 1;
    const auto* dataTable = reinterpret_cast<const D2ConditionLinkerView*>(DATATBLS_GetDataTables(nDataFlag));

    CONDITIONS_ASSERT(dataTable->hPlayerClassCodeIdx);
    CONDITIONS_ASSERT(dataTable->hMonsterStatsIdx);
    CONDITIONS_ASSERT(dataTable->hMissileStatsIdx);
    CONDITIONS_ASSERT(dataTable->hItemIdx);

    const auto* pPlayerMap = dataTable->hPlayerClassCodeIdx;
    if (pPlayerMap && strlen(szToken) <= 4)
    {
        const int nIndex = FindItemCodeIndex(pPlayerMap, PackConditionCode(szToken), 0);
        if (nIndex >= 0)
            return nIndex;
    }

    if (auto* pMonsterLinker = dataTable->hMonsterStatsIdx)
    {
        const int nIndex = sub_00000001407D3200(pMonsterLinker, szToken, 0);
        if (nIndex >= 0)
            return nIndex;
    }
    if (auto* pMissileLinker = dataTable->hMissileStatsIdx)
    {
        const int nIndex = sub_00000001407D3200(pMissileLinker, szToken, 0);
        if (nIndex >= 0)
            return nIndex;
    }

    if (dataTable->hItemIdx && strlen(szToken) <= 4)
    {
        const int nIndex = DATATBLS_GetItemIndexFromCode(nDataFlag, PackConditionCode(szToken));
        if (nIndex >= 0)
            return nIndex;
    }

    if ([&](...) -> bool {
        static D2DetailedAssertSite site = { __FILE__, __LINE__,
            "\"Unknown unit class while parsing param string.\"", "Assertion Failed", "BC_ASSERT: false" };
        return sub_00000001400D7E70(&site, "Unknown unit class while parsing param string.", &szToken);
    }())
        __debugbreak();

    return -1;
}

#undef CONDITIONS_ASSERT
