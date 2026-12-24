// Passes the pointer at +0x00 and the object itself to sub_0000000140ADB740.

struct sub_0000000140ADB730_Object
{
    void* pOwner;                   // +0x00
};

void sub_0000000140ADB740(void* pOwner, sub_0000000140ADB730_Object* pObject);   // 0x0000000140ADB740

// 0x0000000140ADB730
void sub_0000000140ADB730(sub_0000000140ADB730_Object* pObject)
{
    return sub_0000000140ADB740(pObject->pOwner, pObject);
}
