// Calls the object's first virtual with its member at +0x18 and reports success.

struct sub_0000000140C3CF80_Object
{
    virtual void vf00(void* pMember);
    char _unk0x08[0x10];
    char tMember;                                    // +0x18
};

// 0x0000000140C3CF80
bool sub_0000000140C3CF80(sub_0000000140C3CF80_Object* pObject)
{
    pObject->vf00(&pObject->tMember);
    return true;
}
