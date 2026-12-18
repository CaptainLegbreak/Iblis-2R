// Runs 0x140AA3D50 on the member at +0x40 and returns the object.

struct sub_0000000140A470D0_Object
{
    char _unk0x00[0x40];
    char tMember;                                    // +0x40
};

void sub_0000000140AA3D50(void* pMember);   // 0x0000000140AA3D50

// 0x0000000140A470D0
sub_0000000140A470D0_Object* sub_0000000140A470D0(sub_0000000140A470D0_Object* pObject)
{
    sub_0000000140AA3D50(&pObject->tMember);
    return pObject;
}
