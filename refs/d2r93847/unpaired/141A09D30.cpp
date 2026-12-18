// The out-of-line data accessor of a blz string (string.h line 439 asserts the length): returns the pointer.
#include "D2Assert.h"

struct sub_0000000141A09D30_String
{
    const char* pData;                               // +0x00
    unsigned long long nLength;                      // +0x08

    const char* data() const;
};

// 0x0000000141A09D30
const char* sub_0000000141A09D30_String::data() const
{
#line 439 "package_cache\\blz\\3.11.4\\include\\blz\\string.h"
    D2_ASSERT(nLength != 0);
    return pData;
}
