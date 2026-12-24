// Accessor shape read from the disassembly.

struct sub_00000001412AC4E0_Object
{
    char unk0x00[0xB8];
    unsigned short field;    // +0xB8
};

// 0x00000001412AC4E0
unsigned short sub_00000001412AC4E0(sub_00000001412AC4E0_Object* pObject)
{
    return pObject->field;
}
