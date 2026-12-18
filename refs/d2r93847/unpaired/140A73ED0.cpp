// The member at +0x30 of the block the object's fifth virtual (+0x20) returns.

struct sub_0000000140A73ED0_Block
{
    char _unk0x00[0x30];
    char tMember;                                    // +0x30
};

struct sub_0000000140A73ED0_Object
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual sub_0000000140A73ED0_Block* vf20();
};

// 0x0000000140A73ED0
void* sub_0000000140A73ED0(sub_0000000140A73ED0_Object* pObject)
{
    return &pObject->vf20()->tMember;
}
