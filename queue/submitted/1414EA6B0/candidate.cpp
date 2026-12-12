// Accessor shape read from the disassembly.

struct sub_00000001414EA6B0_Object
{
    char unk0x00[0x138];
    char aField[1];    // +0x138
};

// 0x00000001414EA6B0
char* sub_00000001414EA6B0(sub_00000001414EA6B0_Object* pObject)
{
    return pObject->aField;
}
