// Accessor shape read from the disassembly.

struct sub_00000001412AC4C0_Inner
{
    void* field;    // +0x0
};

struct sub_00000001412AC4C0_Object
{
    char unk0x00[0x40];
    sub_00000001412AC4C0_Inner* pInner;    // +0x40
};

// 0x00000001412AC4C0
void* sub_00000001412AC4C0(sub_00000001412AC4C0_Object* pObject)
{
    return pObject->pInner->field;
}
