// Accessor shape read from the disassembly.

struct sub_00000001412AC4D0_Object
{
    char unk0x00[0x80];
    unsigned short field;    // +0x80
};

// 0x00000001412AC4D0
unsigned short sub_00000001412AC4D0(sub_00000001412AC4D0_Object* pObject)
{
    return pObject->field;
}
