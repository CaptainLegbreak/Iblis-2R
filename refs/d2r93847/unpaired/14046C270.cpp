// The out-of-line data() of a blz::string_view (string_view.h line 196 asserts the length): returns the pointer.
#include "D2Assert.h"

struct sub_000000014046C270_StringView
{
    const char* pData;                               // +0x00
    unsigned long long nLength;                      // +0x08

    const char* data() const;
};

// 0x000000014046C270
const char* sub_000000014046C270_StringView::data() const
{
#line 196 "package_cache\\blz\\3.11.4\\include\\blz\\string_view.h"
    D2_ASSERT(nLength != 0);
    return pData;
}
