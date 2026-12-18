// Runs 0x140C8E9E0 on the member at +0x40, then 0x140C8CD20 on the object.

struct sub_0000000140C9B8E0_Object
{
    char _unk0x00[0x40];
    char tMember;                                    // +0x40
};

void sub_0000000140C8E9E0(void* pMember);   // 0x0000000140C8E9E0
void sub_0000000140C8CD20(sub_0000000140C9B8E0_Object* pObject);   // 0x0000000140C8CD20

// 0x0000000140C9B8E0
void sub_0000000140C9B8E0(sub_0000000140C9B8E0_Object* pObject)
{
    sub_0000000140C8E9E0(&pObject->tMember);
    sub_0000000140C8CD20(pObject);
}
