// Entry n of the table (+0x30) of the block the object's sixth virtual (+0x28) returns.

struct sub_0000000140A73E60_Block
{
    char _unk0x00[0x30];
    void** ppEntries;                                // +0x30
};

struct sub_0000000140A73E60_Object
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual sub_0000000140A73E60_Block* vf28();
};

// 0x0000000140A73E60
void* sub_0000000140A73E60(sub_0000000140A73E60_Object* pObject, unsigned int nIndex)
{
    return pObject->vf28()->ppEntries[nIndex];
}
