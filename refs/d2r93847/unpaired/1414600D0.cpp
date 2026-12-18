// TileLib.cpp: the 16-bit value at +0x06, verifying the object (the check does not return).
#include "D2Assert.h"

// TileLib's verification that does not return: the record says "Verification Failed", the function goes on.
#define D2_VERIFY_NORETURN(expr) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" }; \
        return D2_ReportAssert(&site); }()) __debugbreak(); } } while (0)

struct sub_00000001414600D0_Object
{
    char _unk0x00[0x6];
    unsigned short n06;                              // +0x06
};

// 0x00000001414600D0
unsigned short sub_00000001414600D0(sub_00000001414600D0_Object* pObject)
{
#line 152 "D2CMP\\src\\TileLib.cpp"
    D2_VERIFY_NORETURN(pObject);
    return pObject->n06;
}
