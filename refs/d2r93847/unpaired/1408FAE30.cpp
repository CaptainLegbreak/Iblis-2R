// blz::optional value accessor (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set and
// returns the storage at +0 (the flag is at +0x4). Written as a plain member function.
#include "D2Assert.h"

struct sub_00000001408FAE30_Optional
{
    unsigned char aStorage[0x4];                    // +0x00
    bool bHasValue;                                  // +0x4

    void* sub_00000001408FAE30();
};

// 0x00000001408FAE30
void* sub_00000001408FAE30_Optional::sub_00000001408FAE30()
{
#line 277 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
