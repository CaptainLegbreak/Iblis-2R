// 0x00000001413C4EE0  blz::optional value accessor
// (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set (flag at +0x90) and returns the
// storage at +0. Written as a plain member function, as 0x1413BD5A0 and the verified 0x140162B20.
#include "D2Assert.h"

struct sub_00000001413C4EE0_Optional
{
    unsigned char aStorage[0x90];                     // +0x00
    bool bHasValue;                                  // +0x90

    void* sub_00000001413C4EE0();
};

// 0x00000001413C4EE0
void* sub_00000001413C4EE0_Optional::sub_00000001413C4EE0()
{
#line 228 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
