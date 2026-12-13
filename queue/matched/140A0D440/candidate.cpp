// Accessor shape read from the disassembly.

struct sub_0000000140A0D440_Object
{
    char unk0x00[0x1A0];
    unsigned short field;    // +0x1A0
};

// 0x0000000140A0D440
unsigned short sub_0000000140A0D440(sub_0000000140A0D440_Object* pObject)
{
    return pObject->field;
}
