// Accessor shape read from the disassembly.

struct sub_00000001414DF0F0_Object
{
    char unk0x00[0x691];
    unsigned char field;    // +0x691
};

// 0x00000001414DF0F0
void sub_00000001414DF0F0(sub_00000001414DF0F0_Object* pObject)
{
    pObject->field = 1;
}
