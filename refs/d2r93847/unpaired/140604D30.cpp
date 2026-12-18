// blz::optional value accessor (package_cache/blz/3.11.4/include/blz/optional.h): asserts the value is set and
// returns the storage at +0 (the flag is at +0x10). Written as a plain member function.
#include "D2Assert.h"

struct sub_0000000140604D30_Optional
{
    unsigned char aStorage[0x10];                    // +0x00
    bool bHasValue;                                  // +0x10

    void* sub_0000000140604D30();
};

// 0x0000000140604D30
void* sub_0000000140604D30_Optional::sub_0000000140604D30()
{
#line 250 "package_cache\\blz\\3.11.4\\include\\blz\\optional.h"
    D2_ASSERT(bHasValue);
    return aStorage;
}
