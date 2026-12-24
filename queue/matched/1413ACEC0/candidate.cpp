// Accessor shape read from the disassembly.

struct sub_00000001413ACEC0_Inner
{
    char unk0x00[0x10];
    int field;    // +0x10
};

struct sub_00000001413ACEC0_Object
{
    char unk0x00[0x8];
    sub_00000001413ACEC0_Inner* pInner;    // +0x8
};

// 0x00000001413ACEC0
int sub_00000001413ACEC0(sub_00000001413ACEC0_Object* pObject)
{
    return pObject->pInner->field;
}
