// 0x00000001410A2380  package_cache\prism\2afda49\runtime\src\api\null\null_backend.cpp
// D2R-only (D2Prism renderer, null backend): an entry point this backend does not support. It asserts and returns
// a failed result.
#include "D2Assert.h"

struct PrismResult
{
    bool bFailed;                                      // +0x00
    unsigned char nKind;                               // +0x01
    int nDetail;                                       // +0x04

};

class NullBackend
{
public:
    PrismResult sub_00000001410A2380_NotSupported();
};

// 0x00000001410A2380
PrismResult NullBackend::sub_00000001410A2380_NotSupported()
{
#line 561 "package_cache\\prism\\2afda49\\runtime\\src\\api\\null\\null_backend.cpp"
    D2_ASSERT(false);
    return { true, 0, 0 };
}
