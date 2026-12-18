// 0x00000001403A7B30  DATATBLS_CreateItemTypeTreasureClasses
// Based on Iblis-Codex DATATBLS_CreateItemTypeTreasureClasses (1.14d 0x006541C0, Source/D2Common/DATATBLS/MonsterTbls.cpp).
// D2R reads the item-type table through CmnAccess.h's checked getter, narrows the counts (Fog NarrowCast.h), copies the
// class name into the record and flags items that carry a D2R-only column (+0x104).
#include "D2Assert.h"

using Size = unsigned long long;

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

struct D2ItemTypesTxt
{
    char _unk0x00[0x1D];
    unsigned char nTreasureClass;                    // +0x1D
    unsigned char nRarity;                           // +0x1E
    char _unk0x1F[0xC9];
};

struct D2ItemsTxt
{
    char _unk0x00[0xFE];
    unsigned short wVersion;                         // +0xFE
    char _unk0x100[0x4];
    int nUnk104;                                     // +0x104
    char _unk0x108[0x5];
    unsigned char nLevel;                            // +0x10D
    char _unk0x10E[0x20];
    short nPrimaryType;                              // +0x12E
    char _unk0x130[0xA];
    unsigned char nQuest;                            // +0x13A
    char _unk0x13B[0x8];
    unsigned char nSpawnable;                        // +0x143
};

struct D2ItemsTable
{
    const D2ItemsTxt* pRows;                         // +0x00
    unsigned long long nCount;                       // +0x08
};

struct D2ItemTypesVector
{
    D2ItemTypesTxt* pData;
    Size nSize;

    __forceinline const D2ItemTypesTxt& operator[](Size n) const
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

    Size size() const { return nSize; }
};

struct D2TxtLinkStrc;

struct D2DataTablesStrc
{
    unsigned char pad0x00[0x1340];
    D2TxtLinkStrc* pItemTypesLinker;                 // +0x1340
    D2ItemTypesVector tItemTypes;                     // +0x1348
};

struct D2TCExInfoStrc
{
    char _unk0x00[0x8];
    short nItemId;                                   // +0x08 (D2RLoader widens the store to 32 bits)
    short nTxtRow;                                   // +0x0A
    unsigned char nFlags;                            // +0x0C
    unsigned char nFlags2;                           // +0x0D
};

struct D2TCExShortStrc
{
    short nGroup;                                    // +0x00
    short nLevel;                                    // +0x02
    char _unk0x04[0x14];
    int nPicks;                                      // +0x18
    char _unk0x1C[0x8];
    unsigned char nFlags;                            // +0x24
    char _unk0x25[0x2B];
    char szName[0x100];                              // +0x50
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
D2TCExShortStrc* DATATBLS_NewTreasureClassEx(unsigned char nDataSet, const char* szTreasureClass);   // 0x00000001403A6DC0
const D2ItemsTable* DATATBLS_GetItemsTable(unsigned char nDataSet);   // 0x0000000140314180
int FOG_GetStringFromLinkIndex(D2TxtLinkStrc* pLinker, int nIndex, char* szText);   // 0x0000000140A12070
int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050
void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int ITEMS_CheckItemTypeIdByItemId(unsigned char nDataSet, unsigned int nItemId, int nType);   // 0x0000000140373A60
const D2ItemTypesTxt* DATATBLS_GetItemTypesTxtRecord(unsigned char nDataFlag, int nItemType);   // 0x000000014036A4B0
D2TCExInfoStrc* DATATBLS_AddTreasureClassInfo(D2TCExShortStrc* pTCExShort);
void DATATBLS_UpdateTreasureClassProbabilities(D2TCExShortStrc* pTCExShort, D2TCExInfoStrc* pTCExInfo, int nProbability, int bExpansion);
extern unsigned short gwTreasureClassItemTypes;   // 0x0000000142A9BCEC

template <class T, class U>
static __forceinline T NarrowCast(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && (nNarrowValue < 0) == (nValue < 0));
    return nNarrowValue;
}

static __forceinline const D2ItemTypesTxt* DATATBLS_GetItemTypesRecord(unsigned char nDataSet, int nIndex)
{
    const D2DataTablesStrc* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nIndex >= 0 && size_t(nIndex) < dataTable->tItemTypes.size()))
    {
        if ([](...) -> bool
        {
#line 1815 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nIndex >= 0 && size_t(nIndex) < dataTable->itemTypes.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nIndex >= 0 && size_t(nIndex) < dataTable->tItemTypes.size())
        return &dataTable->tItemTypes[size_t(nIndex)];

    return nullptr;
}

// 0x00000001403A7B30
void DATATBLS_CreateItemTypeTreasureClasses(unsigned char nDataSet)
{
    char szName[32];
    char szCode[8];

    const D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nDataSet);
    DATATBLS_NewTreasureClassEx(nDataSet, "");
    const D2ItemsTable* pItemDataTables = DATATBLS_GetItemsTable(nDataSet);

    for (int i = 0; i < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->tItemTypes.size()); ++i)
    {
        const D2ItemTypesTxt* pItemTypesTxtRecord = DATATBLS_GetItemTypesRecord(nDataSet, i);
        if (!pItemTypesTxtRecord)
        {
            break;
        }

        if (pItemTypesTxtRecord->nTreasureClass)
        {
            ++gwTreasureClassItemTypes;

            int nLevel = 3;
            do
            {
                if (FOG_GetStringFromLinkIndex(pDataTables->pItemTypesLinker, i, szCode))
                {
                    SStrPrintf(szName, sizeof(szName), "%s%d", szCode, nLevel);
                    D2TCExShortStrc* pTCExTxtRecord = DATATBLS_NewTreasureClassEx(nDataSet, szName);
                    if (pTCExTxtRecord)
                    {
                        pTCExTxtRecord->nPicks = 1;
                        pTCExTxtRecord->nGroup = 0;
                        pTCExTxtRecord->nLevel = nLevel - 3;
                        sub_0000000141227A80(pTCExTxtRecord->szName, sizeof(pTCExTxtRecord->szName), szName, sizeof(pTCExTxtRecord->szName));

                        for (Size j = 0; j < pItemDataTables->nCount; ++j)
                        {
                            D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, NarrowCast<unsigned int>(j));
                            if (pItemsTxtRecord && !pItemsTxtRecord->nQuest && pItemsTxtRecord->nSpawnable && ITEMS_CheckItemTypeIdByItemId(nDataSet, NarrowCast<int>(j), i)
                                && (i == 38 || !ITEMS_CheckItemTypeIdByItemId(nDataSet, NarrowCast<int>(j), 38))
                                && pItemsTxtRecord->nLevel > nLevel - 3 && pItemsTxtRecord->nLevel <= nLevel)
                            {
                                const D2ItemTypesTxt* pTypeRecord = DATATBLS_GetItemTypesTxtRecord(nDataSet, pItemsTxtRecord->nPrimaryType);
                                if (pTypeRecord)
                                {
                                    const int nProbability = pTypeRecord->nRarity > 1 ? pTypeRecord->nRarity : 1;
                                    D2TCExInfoStrc* pTCExInfo = DATATBLS_AddTreasureClassInfo(pTCExTxtRecord);
                                    pTCExInfo->nItemId = (short)j;
                                    if (pItemsTxtRecord->wVersion >= 100)
                                    {
                                        pTCExInfo->nFlags |= 0x10;
                                    }
                                    if (pItemsTxtRecord->nUnk104 != -1)
                                    {
                                        pTCExTxtRecord->nFlags |= 0x80;
                                        pTCExInfo->nFlags |= 0x40;
                                        pTCExInfo->nFlags2 |= 4;
                                    }
                                    DATATBLS_UpdateTreasureClassProbabilities(pTCExTxtRecord, pTCExInfo, nProbability, pItemsTxtRecord->wVersion >= 100);
                                }
                            }
                        }
                    }
                }
                nLevel += 3;
            }
            while (nLevel <= 96);
        }
    }
}
