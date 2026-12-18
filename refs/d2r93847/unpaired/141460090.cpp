// The address of the object's member at +0x28, asserting the object. Written from the disassembly.
#include "D2Assert.h"

// TileLib's verification that does not return: the record says "Verification Failed", the function goes on.
#define D2_VERIFY_NORETURN(expr) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" }; \
        return D2_ReportAssert(&site); }()) __debugbreak(); } } while (0)

struct sub_0000000141460090_Object
{
    char _unk0x00[0x28];
    char a28[1];                                     // +0x28
};

// 0x0000000141460090
char* sub_0000000141460090(sub_0000000141460090_Object* pObject)
{
#line 182 "D2CMP\\src\\TileLib.cpp"
    D2_VERIFY_NORETURN(pObject);
    return pObject->a28;
}
