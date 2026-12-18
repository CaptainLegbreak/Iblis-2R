// Runs 0x140C8C130 on the member at +0x10, then 0x140A585F0 on the object.

struct sub_0000000140C8C1A0_Object
{
    char _unk0x00[0x10];
    char tMember;                                    // +0x10
};

void sub_0000000140C8C130(void* pMember);   // 0x0000000140C8C130
void sub_0000000140A585F0(sub_0000000140C8C1A0_Object* pObject);   // 0x0000000140A585F0

// 0x0000000140C8C1A0
void sub_0000000140C8C1A0(sub_0000000140C8C1A0_Object* pObject)
{
    sub_0000000140C8C130(&pObject->tMember);
    sub_0000000140A585F0(pObject);
}
