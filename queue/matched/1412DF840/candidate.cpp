// Accessor shape read from the disassembly.

struct sub_00000001412DF840_Object
{
    char unk0x00[0xB0];
    unsigned short field;    // +0xB0
};

// 0x00000001412DF840
unsigned short sub_00000001412DF840(sub_00000001412DF840_Object* pObject)
{
    return pObject->field;
}
