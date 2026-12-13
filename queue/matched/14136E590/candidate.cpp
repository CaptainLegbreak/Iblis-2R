// Accessor shape read from the disassembly.

struct sub_000000014136E590_Object
{
    char unk0x00[0xB0];
    unsigned short field;    // +0xB0
};

// 0x000000014136E590
unsigned short sub_000000014136E590(sub_000000014136E590_Object* pObject)
{
    return pObject->field;
}
