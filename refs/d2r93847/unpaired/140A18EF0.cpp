// blz::string::back(): asserts the string is not empty and returns the address of its last character.
#include "D2Assert.h"

struct sub_0000000140A18EF0_String
{
    char* pData;                                     // +0x00
    unsigned long long nSize;                        // +0x08

    char& back();
};

// 0x0000000140A18EF0
char& sub_0000000140A18EF0_String::back()
{
#line 453 "package_cache\\blz\\3.11.4\\include\\blz\\string.h"
    D2_ASSERT(nSize != 0);
    return pData[nSize - 1];
}
