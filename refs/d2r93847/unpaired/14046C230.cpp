// blz::string_view::back(): asserts the view is not empty and returns the address of its last character.
#include "D2Assert.h"

struct sub_000000014046C230_StringView
{
    const char* pData;                               // +0x00
    unsigned long long nSize;                        // +0x08

    const char& back() const;
};

// 0x000000014046C230
const char& sub_000000014046C230_StringView::back() const
{
#line 203 "package_cache\\blz\\3.11.4\\include\\blz\\string_view.h"
    D2_ASSERT(nSize != 0);
    return pData[nSize - 1];
}
