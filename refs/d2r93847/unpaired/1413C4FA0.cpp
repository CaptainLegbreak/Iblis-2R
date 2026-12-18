// blz::optional value accessor (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set and
// returns the storage at +0 (the flag is at +0x50). Written as a plain member function.
#include "D2Assert.h"

struct sub_00000001413C4FA0_Optional
{
    unsigned char aStorage[0x50];                    // +0x00
    bool bHasValue;                                  // +0x50

    void* sub_00000001413C4FA0();
};

// 0x00000001413C4FA0
void* sub_00000001413C4FA0_Optional::sub_00000001413C4FA0()
{
#line 243 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
