// 0x00000001401E75F0  Source/D2Client/UI/Widgets/HireablesPanel.cpp
// D2R-only (hireables panel). Refreshes the panel: disables and hides every entry widget (a blz::vector of
// blz::unique_ptr widgets at +0x58, vector.h 459 and mem_unique_ptr.h 226 asserts), then hides the panel in the
// modes and panels that do not show it; otherwise shows it when the player has a roster pet (or a hireling outside
// that game type) and syncs UI var 0x12, refills the entries: the panel's first entry (0x1401E80E0), the hireling
// (0x1401E78B0), then every PetType.txt class with a group (+0x12) while there is room: group 3 by class
// (0x1401E7C60), the others one entry each (0x1401E8750, with the count when the group is 2). Ends with the
// D2RCore-redirected refresh and clears UI var 0x12 when no entry was added.

typedef unsigned long long size_t;

#include "D2Assert.h"

struct D2UnitStrc;

struct D2WidgetNodeStrc
{
    unsigned char pad0000[0x10];
    D2WidgetNodeStrc* pParent;
};

struct D2WidgetStrc
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);
    virtual D2WidgetNodeStrc* GetNode();
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

template <typename T>
struct BlzUniquePtr
{
    T* pObject;

    T* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

template <typename T>
struct BlzVector
{
    T* pData;                                        // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity;                                // +0x10

    T& operator[](size_t n)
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

struct HireablesPanel : D2WidgetStrc
{
    char _unk0x008[0x58 - 0x08];
    BlzVector<BlzUniquePtr<D2WidgetStrc>> tEntries;  // +0x58
    char _unk0x070[0x168 - 0x70];
    int nFirstEntries;                               // +0x168
    int nMaxEntries;                                 // +0x16C
    char _unk0x170[0x180 - 0x170];
    bool bSkipFirstEntries;                          // +0x180
    char _unk0x181[0x1C8 - 0x181];
    D2WidgetStrc* pHirelingEntry;                    // +0x1C8
    int nEntries;                                    // +0x1D0
    int nFadeStart;                                  // +0x1D4
};

struct D2PetTypeTxt
{
    unsigned char pad0000[0x12];
    unsigned char nGroup;                            // +0x12
};

struct D2DataTables
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;       // +0x12E0
};

extern int g_0000000142A96978;   // 0x0000000142A96978

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_00000001400B9B80();   // 0x00000001400B9B80
unsigned char sub_00000001400CE500(int nPanel);   // 0x00000001400CE500
int sub_000000014013AC40_IsInRoster(D2UnitStrc* pUnit);   // 0x000000014013AC40
int sub_00000001401366F0(D2UnitStrc* pUnit);   // 0x00000001401366F0
void sub_00000001400C7D30(int nUIVar, int nState);   // 0x00000001400C7D30
void sub_00000001400CD7C0(int nId, int nValue);   // 0x00000001400CD7C0
bool sub_00000001401E80E0(HireablesPanel* pPanel);   // 0x00000001401E80E0
bool sub_00000001401E78B0(HireablesPanel* pPanel);   // 0x00000001401E78B0
bool sub_00000001401E7C60(HireablesPanel* pPanel, int nPetType);   // 0x00000001401E7C60
bool sub_00000001401E8750(HireablesPanel* pPanel, int nPetType, bool bShowCount);   // 0x00000001401E8750
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
D2PetTypeTxt* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataFlag, int nPetClass);   // 0x000000014013A4F0
// Call redirected by D2RLoader to D2RCore; the original callee is unknown.
void sub_00000001401E7870_Unknown(HireablesPanel* pPanel);

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline int DATATBLS_GetPetTypeCount(unsigned char nDataSet)
{
    return NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nPetTypeTxtRecordCount);
}

// 0x00000001401E75F0
void sub_00000001401E75F0(HireablesPanel* pPanel)
{
    for (int i = 0; i < pPanel->nMaxEntries; ++i)
    {
        pPanel->tEntries[i]->SetEnabled(false);
        pPanel->tEntries[i]->SetVisible(false);
    }

    D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
    const unsigned char nDataSet = UNITS_GetDataSet(pPlayer);
    const int nMode = sub_00000001400B9B80();
    if (g_0000000142A96978 == 2 || nMode == 2 || nMode == 3 || sub_00000001400CE500(9) || sub_00000001400CE500(0x1B))
    {
        pPanel->SetEnabled(false);
        pPanel->nFadeStart = 0;
        return;
    }

    if (sub_000000014013AC40_IsInRoster(pPlayer) || (sub_00000001401366F0(pPlayer) && g_0000000142A96978 != 1))
    {
        pPanel->SetEnabled(true);
        if (!sub_00000001400CE500(0x12))
        {
            sub_00000001400CD7C0(0x12, 0);
        }
    }
    else
    {
        pPanel->SetEnabled(false);
        if (sub_00000001400CE500(0x12))
        {
            sub_00000001400C7D30(0x12, 0);
        }
    }

    pPanel->nEntries = 0;
    pPanel->pHirelingEntry = nullptr;
    bool bAdded = sub_00000001401E80E0(pPanel);
    if (pPanel->bSkipFirstEntries)
    {
        pPanel->nEntries = pPanel->nFirstEntries;
    }

    bAdded |= sub_00000001401E78B0(pPanel);
    for (int nPetType = 0; nPetType < DATATBLS_GetPetTypeCount(nDataSet); ++nPetType)
    {
        D2PetTypeTxt* pPetTypeTxt = sub_000000014013A4F0_GetPetTypeRecord(nDataSet, nPetType);
        if (pPetTypeTxt && pPetTypeTxt->nGroup && pPanel->nEntries < pPanel->nMaxEntries)
        {
            if (pPetTypeTxt->nGroup == 3)
            {
                bAdded |= sub_00000001401E7C60(pPanel, nPetType);
            }
            else
            {
                bAdded |= sub_00000001401E8750(pPanel, nPetType, pPetTypeTxt->nGroup == 2);
            }
        }
    }

    sub_00000001401E7870_Unknown(pPanel);
    if (!bAdded)
    {
        sub_00000001400C7D30(0x12, 0);
    }
}
