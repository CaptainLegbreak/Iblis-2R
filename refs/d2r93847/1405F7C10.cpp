// 0x0000000140856220
// D2R-only (widget UI): finds a direct child widget by name: walks the widget's children (a blz::vector of
// blz::unique_ptr at +0x58, asserted non-null by operator->) and returns the first whose name (+0x08) compares equal
// (0x1412277A0 returns 0), else null.

#include "D2Assert.h"

struct D2WidgetNameStrc;

int sub_00000001412277A0(D2WidgetNameStrc* pName, const char* szName);   // 0x00000001412277A0

struct D2WidgetStrc;

template <typename T>
struct WidgetUniquePtr
{
    T* pObject;

    T* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

struct D2WidgetStrc
{
    void* pVTable;                                     // +0x00
    D2WidgetNameStrc* pName;                           // +0x08
    char _unk0x10[0x48];
    WidgetUniquePtr<D2WidgetStrc>* pChildren;          // +0x58
    unsigned long long nChildren;                      // +0x60
};

// 0x0000000140856220
D2WidgetStrc* sub_0000000140856220(D2WidgetStrc* pWidget, const char* szName)
{
    WidgetUniquePtr<D2WidgetStrc>* pEnd = pWidget->pChildren + pWidget->nChildren;
    for (WidgetUniquePtr<D2WidgetStrc>* pChild = pWidget->pChildren; pChild != pEnd; ++pChild)
    {
        if (!sub_00000001412277A0((*pChild)->pName, szName))
        {
            return pChild->pObject;
        }
    }

    return nullptr;
}
