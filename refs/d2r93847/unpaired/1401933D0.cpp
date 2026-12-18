// 0x00000001401933D0  blz::list erase
// D2R-only (auto gold pickup): blz::list<int>::erase(iterator) for the auto gold manager's list of item ids:
// asserts the node is not the end (list.h line 987), unlinks and frees it, and returns the next one.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct D2GoldListNodeBase
{
    D2GoldListNodeBase* pPrev;                       // +0x00
    D2GoldListNodeBase* pNext;                       // +0x08
};

struct D2GoldListNode : D2GoldListNodeBase
{
    int nUnitId;                                     // +0x10
};

struct D2GoldListIterator
{
    D2GoldListNodeBase* p;
};

struct D2GoldList
{
    D2GoldListNodeBase m_end;                        // +0x00
    unsigned long long m_size;                       // +0x10

    D2GoldListIterator erase(D2GoldListIterator it);
};

// 0x00000001401933D0
D2GoldListIterator D2GoldList::erase(D2GoldListIterator it)
{
    D2GoldListNodeBase* p = it.p;
    D2GoldListNodeBase* pNext = p->pNext;
    if (!(p != &m_end))
    {
        if ([](...) -> bool
        {
#line 987 "package_cache\\blz\\3.11.4\\include\\blz\\list.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: p != &m_end" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    p->pPrev->pNext = p->pNext;
    p->pNext->pPrev = p->pPrev;
    DamageAllocator* pAllocator = FOG_GetAllocator();
    pAllocator->pVTable->pfFree(pAllocator, p);
    --m_size;
    D2GoldListIterator tNext = { pNext };
    return tNext;
}
