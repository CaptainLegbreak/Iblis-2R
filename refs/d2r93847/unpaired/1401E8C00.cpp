// 0x00000001401E8C00  Source/D2Client/UI/Widgets/HireablesPanel.cpp
// D2R-only (hireables panel). Pet visitor of the panel's icon collection (0x1401E7C60): for a pet of the wanted
// type, looks up its icon (0x1401E6560) and appends {id, icon, frame, flag} to the collector's vector. The append is
// blz vector's push_back with the reserve inlined (the shape of the verified 0x14059A210 / 0x14059C890): the value
// may lie inside the vector, so it is re-read from there after growing.

typedef unsigned long long size_t;

#include "D2Assert.h"

struct D2UnitStrc;
struct HireablesPanel;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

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
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct HireablesPetIcon
{
    HireablesPetIcon() {}

    int nPetId;                                      // +0x00
    int nIcon;                                       // +0x04
    int nSlot;                                       // +0x08
    bool bFlag;                                      // +0x0C
};

struct HireablesPetIconList
{
    HireablesPetIcon* pData;                         // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x07FFFFFFFFFFFFFF;
    }

    void Reserve(size_t n)
    {
        if (n > MaxSize())
        {
            if ([&n, this](...) -> bool
                {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n <= max_size()" };
                    const size_t nMax = MaxSize();
                    return D2_ReportSizeComparison(&site, &n, &nMax);
                }())
                __debugbreak();
        }

        size_t nNewCapacity = n;
        if (nNewCapacity <= this->nCapacity)
        {
            return;
        }

        const size_t nGrown = this->nCapacity + this->nCapacity / 2;
        nNewCapacity = BlzMax(nNewCapacity, nGrown);

        this->nCapacity = nNewCapacity;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
        HireablesPetIcon* pData = static_cast<HireablesPetIcon*>(pfAlloc(pAllocator, nNewCapacity * sizeof(HireablesPetIcon), 0x10));

        HireablesPetIcon* pDest = pData;
        HireablesPetIcon* pEnd = this->pData + this->nSize;
        for (HireablesPetIcon* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
        {
            *pDest = *pSource;
        }

        if (!this->bInline)
        {
            HireablesPetIcon* pOld = this->pData;
            DamageAllocator* pFreeAllocator = FOG_GetAllocator();
            pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
        }

        this->pData = pData;
        this->bInline = 0;
    }

    void PushBack(const HireablesPetIcon& tValue)
    {
        const size_t nIndex = &tValue - pData;
        if (nSize == this->nCapacity)
        {
            Reserve(this->nCapacity + 1);
        }

        if (nIndex < nSize)
        {
            pData[nSize] = pData[nIndex];
        }
        else
        {
            pData[nSize] = tValue;
        }
        ++nSize;
    }
};

struct HireablesPetIconCollector
{
    HireablesPanel* pPanel;                          // +0x00
    int nPetType;                                    // +0x08
    HireablesPetIconList* pIcons;                    // +0x10
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int sub_000000014013AB80_GetPetType(int nUnitId);   // 0x000000014013AB80
int sub_00000001401E6560_GetPetIcon(HireablesPanel* pPanel, int nPetType, int nPetId, bool* pbFlag, int* pnSlot);   // 0x00000001401E6560

// 0x00000001401E8C00
void sub_00000001401E8C00(void* pContext, D2UnitStrc* pPet, void* pArg)
{
    HireablesPetIconCollector* pCollector = static_cast<HireablesPetIconCollector*>(pArg);
    if (!pPet || !pCollector)
    {
        return;
    }

#line 564 "D2Client\\src\\UI\\Widgets\\HireablesPanel.cpp"
    const int nPetId = UNITS_GetUnitId(pPet, __FILE__, __LINE__);
    const int nPetType = sub_000000014013AB80_GetPetType(nPetId);
    if (nPetType != pCollector->nPetType)
    {
        return;
    }

    HireablesPetIcon tIcon;
    {
        bool bFlag = false;
        int nSlot = 0;
        const int nIcon = sub_00000001401E6560_GetPetIcon(pCollector->pPanel, pCollector->nPetType, nPetId, &bFlag, &nSlot);
        if (nIcon < 0)
        {
            return;
        }

        tIcon.nPetId = nPetId;
        tIcon.nIcon = nIcon;
        tIcon.nSlot = nSlot;
        tIcon.bFlag = bFlag;
    }
    pCollector->pIcons->PushBack(tIcon);
}
