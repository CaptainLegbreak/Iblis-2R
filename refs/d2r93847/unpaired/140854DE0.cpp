// 0x0000000140854DE0  D2UI\src\Widget.cpp
// D2R-only (widget UI): adds a child widget: asserts the child is not null (Widget.cpp line 51, "Cannot add null
// child"), then pushes it onto the widget's children (a blz::vector of blz::unique_ptr at +0x58, as in the verified
// 0x140856220). The push is blz::vector::push_back(T&&): it remembers where the value sits in case it lives in the
// vector, grows by reserve(size + 1) when full (half again the capacity, allocator 0x1412063C0, elements moved, the
// old range destroyed by 0x1408546A0 and the old block freed unless it is not owned), then moves the value into the
// new last slot. The by-value parameter is destroyed on the way out (virtual destructor, freed through 0x140846010).
// Reserve written after the verified 0x1413B3300. Non-original: reserve and push_back are __forceinline (the compiler
// left push_back out of line otherwise); MoveConstruct stands in for the placement move-construction.
#include "D2Assert.h"

using Size = unsigned long long;

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0
bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs the message assert's site carries the BC_ASSERT details (five fields), as at 0x14048EA70

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void* pFn00;
    void* (*pfAlloc)(DamageAllocator* pAllocator, Size nSize, Size nAlignment);
    void* pFn10;
    void* pFn18;
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
struct D2UIMessagePoolStrc;

struct D2UIMessagePoolVTable
{
    void* pFn00;
    void* pFn08;
    void* pFn10;
    void* pFn18;
    void (*pfFree)(D2UIMessagePoolStrc* pPool, void* pMemory);
};

struct D2UIMessagePoolStrc
{
    D2UIMessagePoolVTable* pVTable;
};

D2UIMessagePoolStrc* sub_0000000140846010();   // 0x0000000140846010

struct D2WidgetStrc;

template <typename T>
struct WidgetUniquePtr
{
    T* pObject;

    explicit WidgetUniquePtr(T* pNewObject) : pObject(pNewObject)
    {
    }

    WidgetUniquePtr(WidgetUniquePtr&& tOther)
    {
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
    }

    // non-original stand-in for the placement move-construction (placement new adds a null check the original lacks)
    static void MoveConstruct(WidgetUniquePtr* pDest, WidgetUniquePtr& tSource)
    {
        T* pObject = tSource.pObject;
        tSource.pObject = nullptr;
        pDest->pObject = pObject;
    }

    ~WidgetUniquePtr()
    {
        if (pObject)
        {
            D2UIMessagePoolStrc* pAllocator = sub_0000000140846010();
            pObject->~T();
            pAllocator->pVTable->pfFree(pAllocator, pObject);
        }
    }
};

struct BlzAllocatorTag
{
};

void sub_00000001408546A0(WidgetUniquePtr<D2WidgetStrc>* pBegin, WidgetUniquePtr<D2WidgetStrc>* pEnd, BlzAllocatorTag tTag);   // 0x00000001408546A0

struct D2WidgetVectorStrc
{
    WidgetUniquePtr<D2WidgetStrc>* pData;            // +0x00
    Size nSize;                                      // +0x08
    Size nCapacity : 63;                             // +0x10
    Size bNotOwned : 1;

    WidgetUniquePtr<D2WidgetStrc>* begin()
    {
        return pData;
    }

    WidgetUniquePtr<D2WidgetStrc>* end()
    {
        return pData + nSize;
    }

    static Size max_size()
    {
        return 0xFFFFFFFFFFFFFFF;
    }

    __forceinline void reserve(Size n)
    {
        BlzAllocatorTag tAllocator;
        if (n > max_size())
        {
            if ([&n, this](...) -> bool
            {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n <= max_size()" };
                const Size nMax = max_size();
                return D2_ReportSizeComparison(&site, &n, &nMax);
            }())
                __debugbreak();
        }

        Size nNewCapacity = n;
        if (nNewCapacity > nCapacity)
        {
            const Size nGrowth = nCapacity + nCapacity / 2;
            nNewCapacity = BlzMax(nNewCapacity, nGrowth);
            nCapacity = nNewCapacity;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            auto pfnAlloc = pAllocator->pVTable->pfAlloc;
            WidgetUniquePtr<D2WidgetStrc>* pNewData = static_cast<WidgetUniquePtr<D2WidgetStrc>*>(pfnAlloc(pAllocator, nNewCapacity * sizeof(WidgetUniquePtr<D2WidgetStrc>), 16));

            WidgetUniquePtr<D2WidgetStrc>* pDest = pNewData;
            for (WidgetUniquePtr<D2WidgetStrc>* pSource = begin(), *pEnd = end(); pSource != pEnd; ++pSource, ++pDest)
            {
                WidgetUniquePtr<D2WidgetStrc>::MoveConstruct(pDest, *pSource);
            }

            sub_00000001408546A0(begin(), end(), tAllocator);

            if (!bNotOwned)
            {
                WidgetUniquePtr<D2WidgetStrc>* pOldData = pData;
                DamageAllocator* pFreeAllocator = FOG_GetAllocator();
                pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOldData);
            }

            bNotOwned = 0;
            pData = pNewData;
        }
    }

    __forceinline void push_back(WidgetUniquePtr<D2WidgetStrc>&& tValue)
    {
        const Size nIndex = &tValue - pData;
        if (nSize == nCapacity)
        {
            reserve(nCapacity + 1);
        }

        if (nIndex < nSize)
        {
            WidgetUniquePtr<D2WidgetStrc>::MoveConstruct(&pData[nSize], pData[nIndex]);
        }
        else
        {
            WidgetUniquePtr<D2WidgetStrc>::MoveConstruct(&pData[nSize], tValue);
        }

        ++nSize;
    }
};

struct D2WidgetStrc
{
    virtual ~D2WidgetStrc();

    char _unk0x08[0x50];
    D2WidgetVectorStrc tChildren;                    // +0x58
};

// 0x0000000140854DE0
void sub_0000000140854DE0_AddChild(D2WidgetStrc* pWidget, D2WidgetStrc* pChildWidget)
{
    if (!pChildWidget)
    {
        if ([](...) -> bool
        {
#line 51 "D2UI\\src\\Widget.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Cannot add null child\"", "Assertion Failed", "BC_ASSERT: childWidget" };
            return D2_ReportAssertMessage(&site, "Cannot add null child");
        }())
            __debugbreak();
        return;
    }

    WidgetUniquePtr<D2WidgetStrc> pChild(pChildWidget);
    pWidget->tChildren.push_back(static_cast<WidgetUniquePtr<D2WidgetStrc>&&>(pChild));
}
