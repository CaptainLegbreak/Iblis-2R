// True when the pointer at +0x28 is null, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000140A126A0_Object
{
    char _unk0x00[0x28];
    void* p28;                                       // +0x28
};

// 0x0000000140A126A0
bool sub_0000000140A126A0(sub_0000000140A126A0_Object* pObject)
{
#line 782 "Fog\\src\\Excel\\Excel.cpp"
    D2_ASSERT(pObject);
    return pObject->p28 == nullptr;
}
