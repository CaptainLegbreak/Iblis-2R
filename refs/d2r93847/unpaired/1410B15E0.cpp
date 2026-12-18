// 0x00000001410B15E0  package_cache\prism\2afda49\runtime\src\api\dx11\dx11_backend.cpp
// D2R-only (D2Prism renderer, dx11 backend): an entry point this backend does not support. It asserts and returns
// a failed result.
#include "D2Assert.h"

struct PrismResult
{
    bool bFailed;                                      // +0x00
    unsigned char nKind;                               // +0x01
    int nDetail;                                       // +0x04

};

class Dx11Backend
{
public:
    PrismResult sub_00000001410B15E0_NotSupported();
};

// 0x00000001410B15E0
PrismResult Dx11Backend::sub_00000001410B15E0_NotSupported()
{
#line 2142 "package_cache\\prism\\2afda49\\runtime\\src\\api\\dx11\\dx11_backend.cpp"
    D2_ASSERT(false);
    return { true, 0, 0 };
}
