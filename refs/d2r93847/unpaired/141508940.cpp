// 0x0000000141508940  scoped callback
// D2R-only (Chronicle / loot filter tooltips): ends a scoped blz::func_poly callback: when an argument is held
// (+0x28), calls the function with it, then destroys the function's implementation (inline in the object, or on
// the heap when bit 0 of the first word is set, then freed) and marks it empty (1).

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

struct D2FuncPolyImpl
{
    virtual void Destroy(bool bFree);                  // +0x00
    virtual void Invoke(void* const& pArgument);       // +0x08
};

struct D2FuncPoly
{
    unsigned long long m_nTagged;                      // +0x00, bit 0: the implementation is on the heap

    bool IsHeap() const { return (m_nTagged & 1) != 0; }

    D2FuncPolyImpl* Impl()
    {
        return IsHeap() ? reinterpret_cast<D2FuncPolyImpl*>(m_nTagged & ~1ull) : reinterpret_cast<D2FuncPolyImpl*>(this);
    }

    void operator()(void* const& pArgument)
    {
        if (!Impl())
        {
            if ([](...) -> bool
            {
#line 197 "package_cache\\blz\\3.11.4\\include\\blz\\func_poly.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: m_func.Impl()" };
                return D2_ReportDetailedAssert(&site);
            }())
                __debugbreak();
        }
        Impl()->Invoke(pArgument);
    }

    void Reset()
    {
        if (D2FuncPolyImpl* pImpl = Impl())
        {
            pImpl->Destroy(false);
            if (IsHeap())
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                auto pfFree = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, Impl());
            }
            m_nTagged = 1;
        }
    }
};

struct D2ScopedCallback
{
    D2FuncPoly tFunction;                              // +0x00
    unsigned char aStorage[0x20];                      // +0x08
    void* pArgument;                                   // +0x28
};

// 0x0000000141508940
void sub_0000000141508940(D2ScopedCallback* pCallback)
{
    if (pCallback->pArgument)
    {
        void* pArgument = pCallback->pArgument;
        pCallback->tFunction(pArgument);
    }
    pCallback->tFunction.Reset();
}
