// Storm TACT ngdp.cpp: asserts the handle (+0x10) and returns +0x50 - +0x48 + +0x40. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000141161460_Object
{
    char _unk0x00[0x10];
    void* pHandle;                                   // +0x10
    char _unk0x18[0x28];
    int n40;                                         // +0x40
    char _unk0x44[0x4];
    int n48;                                         // +0x48
    char _unk0x4C[0x4];
    int n50;                                         // +0x50
};

// 0x0000000141161460
int sub_0000000141161460(sub_0000000141161460_Object* pObject)
{
#line 180 "Storm\\Archive\\src\\TACT\\ngdp.cpp"
    D2_ASSERT(pObject->pHandle != nullptr);
    return pObject->n50 - pObject->n48 + pObject->n40;
}
