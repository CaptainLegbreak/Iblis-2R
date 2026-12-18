// The int at +0x20, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000140A13860_Object
{
    char _unk0x00[0x20];
    int n20;                                    // +0x20
};

// 0x0000000140A13860
int sub_0000000140A13860(sub_0000000140A13860_Object* pObject)
{
#line 180 "Fog\\src\\Excel\\Excel.cpp"
    D2_ASSERT(pObject);
    return pObject->n20;
}
