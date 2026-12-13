// Accessor shape read from the disassembly.

struct sub_00000001414EA6A0_Object
{
    char unk0x00[0xE8];
    char aField[1];    // +0xE8
};

// 0x00000001414EA6A0
char* sub_00000001414EA6A0(sub_00000001414EA6A0_Object* pObject)
{
    return pObject->aField;
}
