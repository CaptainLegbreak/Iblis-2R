// blz::optional value accessor (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set and
// returns the storage at +0 (the flag is at +0x58). Written as a plain member function.
#include "D2Assert.h"

struct sub_00000001413C4F40_Optional
{
    unsigned char aStorage[0x58];                    // +0x00
    bool bHasValue;                                  // +0x58

    void* sub_00000001413C4F40();
};

// 0x00000001413C4F40
void* sub_00000001413C4F40_Optional::sub_00000001413C4F40()
{
#line 228 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
