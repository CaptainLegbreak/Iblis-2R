#include "D2Assert.h"

struct sub_00000001403241C0_Child
{
    unsigned char aUnknown00[0xC8];
    bool bDirty;
};

struct sub_00000001403241C0_Object
{
    unsigned char aUnknown00[8];
    sub_00000001403241C0_Child* pChild;
};

void sub_0000000140323F30(sub_00000001403241C0_Object* pObject);   // 0x0000000140323F30

// 0x00000001403241C0
void sub_00000001403241C0(sub_00000001403241C0_Object* pObject)
{
    sub_0000000140323F30(pObject);
    D2_ASSERT(pObject->pChild);
    pObject->pChild->bDirty = true;
}
