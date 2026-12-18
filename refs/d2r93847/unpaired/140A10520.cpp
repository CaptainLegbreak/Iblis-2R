// True when the pointer at +0x08 is null, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000140A10520_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
};

// 0x0000000140A10520
bool sub_0000000140A10520(sub_0000000140A10520_Object* pObject)
{
#line 790 "Fog\\src\\Excel\\Excel.cpp"
    D2_ASSERT(pObject);
    return pObject->p08 == nullptr;
}
