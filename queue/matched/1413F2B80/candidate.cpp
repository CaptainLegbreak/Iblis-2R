// Accessor shape read from the disassembly.

struct sub_00000001413F2B80_Object
{
    char unk0x00[0xD8];
    char aField[1];    // +0xD8
};

// 0x00000001413F2B80
char* sub_00000001413F2B80(sub_00000001413F2B80_Object* pObject)
{
    return pObject->aField;
}
