// The int at +0x1C, verifying the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000141460150_Object
{
    char _unk0x00[0x1C];
    int n1C;                                    // +0x1C
};

// 0x0000000141460150
int sub_0000000141460150(sub_0000000141460150_Object* pObject)
{
    if (!pObject)
    {
        if ([](...) -> bool
        {
#line 167 "D2CMP\\src\\TileLib.cpp"
            static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
            return D2_ReportAssert(&site);
        }())
            __debugbreak();
    }
    return pObject->n1C;
}
