// blz::optional value accessor (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set and
// returns the storage at +0 (the flag is at +0x4). Written as a plain member function.
#include "D2Assert.h"

struct sub_0000000140162B20_Optional
{
    unsigned char aStorage[0x4];                    // +0x00
    bool bHasValue;                                  // +0x4

    void* sub_0000000140162B20();
};

// 0x0000000140162B20
void* sub_0000000140162B20_Optional::sub_0000000140162B20()
{
#line 284 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
