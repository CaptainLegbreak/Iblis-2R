// Accessor shape read from the disassembly.

struct sub_0000000141332F80_Object
{
    char unk0x00[0xD0];
    unsigned short field;    // +0xD0
};

// 0x0000000141332F80
unsigned short sub_0000000141332F80(sub_0000000141332F80_Object* pObject)
{
    return pObject->field;
}
