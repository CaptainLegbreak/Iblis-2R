// Accessor shape read from the disassembly.

struct sub_00000001414EA6C0_Object
{
    char unk0x00[0x188];
    char aField[1];    // +0x188
};

// 0x00000001414EA6C0
char* sub_00000001414EA6C0(sub_00000001414EA6C0_Object* pObject)
{
    return pObject->aField;
}
