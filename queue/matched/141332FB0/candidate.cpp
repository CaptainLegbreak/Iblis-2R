// Accessor shape read from the disassembly.

struct sub_0000000141332FB0_Object
{
    char unk0x00[0xB8];
    unsigned short field;    // +0xB8
};

// 0x0000000141332FB0
unsigned short sub_0000000141332FB0(sub_0000000141332FB0_Object* pObject)
{
    return pObject->field;
}
