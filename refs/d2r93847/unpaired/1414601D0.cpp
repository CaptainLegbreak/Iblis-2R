// The int at +0x8, verifying the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001414601D0_Object
{
    char _unk0x00[0x8];
    int n8;                                    // +0x8
};

// 0x00000001414601D0
int sub_00000001414601D0(sub_00000001414601D0_Object* pObject)
{
    if (!pObject)
    {
        if ([](...) -> bool
        {
#line 177 "D2CMP\\src\\TileLib.cpp"
            static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
            return D2_ReportAssert(&site);
        }())
            __debugbreak();
    }
    return pObject->n8;
}
