// The int at +0x18, verifying the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000141460190_Object
{
    char _unk0x00[0x18];
    int n18;                                    // +0x18
};

// 0x0000000141460190
int sub_0000000141460190(sub_0000000141460190_Object* pObject)
{
    if (!pObject)
    {
        if ([](...) -> bool
        {
#line 147 "D2CMP\\src\\TileLib.cpp"
            static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
            return D2_ReportAssert(&site);
        }())
            __debugbreak();
    }
    return pObject->n18;
}
