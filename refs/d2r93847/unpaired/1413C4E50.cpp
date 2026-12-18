// 0x00000001413C4E50  blz::optional value accessor
// (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set (flag at +0x220) and returns the
// storage at +0. Written as a plain member function, as the verified 0x140162B20.
#include "D2Assert.h"

struct sub_00000001413C4E50_Optional
{
    unsigned char aStorage[0x220];                     // +0x00
    bool bHasValue;                                  // +0x220

    void* sub_00000001413C4E50();
};

// 0x00000001413C4E50
void* sub_00000001413C4E50_Optional::sub_00000001413C4E50()
{
#line 228 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
