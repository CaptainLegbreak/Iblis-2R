// Runs 0x140A46440 on the member at +0x40 and returns the object.

struct sub_0000000140A45A70_Object
{
    char _unk0x00[0x40];
    char tMember;                                    // +0x40
};

void sub_0000000140A46440(void* pMember);   // 0x0000000140A46440

// 0x0000000140A45A70
sub_0000000140A45A70_Object* sub_0000000140A45A70(sub_0000000140A45A70_Object* pObject)
{
    sub_0000000140A46440(&pObject->tMember);
    return pObject;
}
