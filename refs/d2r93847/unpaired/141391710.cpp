// blz::optional value accessor (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set and
// returns the storage at +0 (the flag is at +0x8). Written as a plain member function.
#include "D2Assert.h"

struct sub_0000000141391710_Optional
{
    unsigned char aStorage[0x8];                    // +0x00
    bool bHasValue;                                  // +0x8

    void* sub_0000000141391710();
};

// 0x0000000141391710
void* sub_0000000141391710_Optional::sub_0000000141391710()
{
#line 284 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
