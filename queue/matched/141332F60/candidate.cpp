// Accessor shape read from the disassembly.

struct sub_0000000141332F60_Object
{
    char unk0x00[0x98];
    unsigned short field;    // +0x98
};

// 0x0000000141332F60
unsigned short sub_0000000141332F60(sub_0000000141332F60_Object* pObject)
{
    return pObject->field;
}
