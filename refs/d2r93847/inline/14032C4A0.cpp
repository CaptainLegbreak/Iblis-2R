// From Iblis-Codex's DATATBLS_GetLevelsTxtRecord (Source/D2Common/DATATBLS/LvlTbls.cpp). D2R asserts the
// id against the 64-bit record count (NarrowCast) and indexes blz::vector, whose operator[] asserts too;
// operator[] as in queue/matched/140314110.
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*);  // 0x0000000140075BF0

struct D2LevelsTxt
{
    unsigned char pad0[0x18C];
};

struct D2LevelsVector
{
    D2LevelsTxt* pData;
    Size nSize;

    __forceinline D2LevelsTxt& operator[](Size n)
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

struct D2DataTables
{
    unsigned char pad0[0x1460];
    D2LevelsVector levels;
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);  // 0x0000000140300A90

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014032C4A0
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(nDataFlag);
#line 284 "D2Common\\src\\DataTbls\\LvlTbls.cpp"
    D2_ASSERT(nLevelId > 0 && nLevelId < NarrowCast<int>(DATATBLS_GetDataTables(nDataFlag)->levels.nSize));
    if (nLevelId > 0 && nLevelId < NarrowCast<int>(DATATBLS_GetDataTables(nDataFlag)->levels.nSize))
    {
        D2LevelsVector& levels = pTables->levels;
        return &levels[nLevelId];
    }

    return nullptr;
}
