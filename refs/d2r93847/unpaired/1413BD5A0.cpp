// 0x00000001413BD5A0  blz::optional value accessor
// (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set (flag at +0x100) and returns the
// storage at +0. Written as a plain member function, as the verified 0x140162B20.
#include "D2Assert.h"

struct sub_00000001413BD5A0_Optional
{
    unsigned char aStorage[0x100];                     // +0x00
    bool bHasValue;                                  // +0x100

    void* sub_00000001413BD5A0();
};

// 0x00000001413BD5A0
void* sub_00000001413BD5A0_Optional::sub_00000001413BD5A0()
{
#line 228 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
