// Accessor shape read from the disassembly.

struct sub_00000001412AC4B0_Object
{
    char unk0x00[0xD0];
    unsigned short field;    // +0xD0
};

// 0x00000001412AC4B0
unsigned short sub_00000001412AC4B0(sub_00000001412AC4B0_Object* pObject)
{
    return pObject->field;
}
