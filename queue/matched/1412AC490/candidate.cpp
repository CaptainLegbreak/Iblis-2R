// Accessor shape read from the disassembly.

struct sub_00000001412AC490_Object
{
    char unk0x00[0x98];
    unsigned short field;    // +0x98
};

// 0x00000001412AC490
unsigned short sub_00000001412AC490(sub_00000001412AC490_Object* pObject)
{
    return pObject->field;
}
