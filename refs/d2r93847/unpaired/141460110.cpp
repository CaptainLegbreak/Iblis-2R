// The int at +0x20, verifying the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000141460110_Object
{
    char _unk0x00[0x20];
    int n20;                                    // +0x20
};

// 0x0000000141460110
int sub_0000000141460110(sub_0000000141460110_Object* pObject)
{
    if (!pObject)
    {
        if ([](...) -> bool
        {
#line 162 "D2CMP\\src\\TileLib.cpp"
            static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
            return D2_ReportAssert(&site);
        }())
            __debugbreak();
    }
    return pObject->n20;
}
