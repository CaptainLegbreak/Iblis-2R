// The int at +0x14, verifying the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000141460210_Object
{
    char _unk0x00[0x14];
    int n14;                                    // +0x14
};

// 0x0000000141460210
int sub_0000000141460210(sub_0000000141460210_Object* pObject)
{
    if (!pObject)
    {
        if ([](...) -> bool
        {
#line 142 "D2CMP\\src\\TileLib.cpp"
            static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
            return D2_ReportAssert(&site);
        }())
            __debugbreak();
    }
    return pObject->n14;
}
