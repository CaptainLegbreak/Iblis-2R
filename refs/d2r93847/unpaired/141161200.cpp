// ngdp.cpp: the int at +0x44, asserting the pointer at +0x10.
#include "D2Assert.h"

struct sub_0000000141161200_Object
{
    char _unk0x00[0x10];
    void* p10;                                       // +0x10
    char _unk0x18[0x2C];
    int n44;                                         // +0x44
};

// 0x0000000141161200
int sub_0000000141161200(sub_0000000141161200_Object* pObject)
{
#line 203 "Storm\\Archive\\src\\TACT\\ngdp.cpp"
    D2_ASSERT(pObject->p10);
    return pObject->n44;
}
