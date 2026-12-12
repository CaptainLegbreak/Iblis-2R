// Accessor shape read from the disassembly.

struct sub_0000000141332FA0_Object
{
    char unk0x00[0x80];
    unsigned short field;    // +0x80
};

// 0x0000000141332FA0
unsigned short sub_0000000141332FA0(sub_0000000141332FA0_Object* pObject)
{
    return pObject->field;
}
