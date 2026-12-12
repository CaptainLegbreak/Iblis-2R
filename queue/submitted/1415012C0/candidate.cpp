// Accessor shape read from the disassembly.

struct sub_00000001415012C0_Object
{
    char unk0x00[0x99];
    unsigned char field;    // +0x99
};

// 0x00000001415012C0
void sub_00000001415012C0(sub_00000001415012C0_Object* pObject)
{
    pObject->field = 1;
}
