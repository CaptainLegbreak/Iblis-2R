// Accessor shape read from the disassembly.

struct sub_0000000140A42E80_Object
{
    char unk0x00[0xC0];
    char aField[1];    // +0xC0
};

// 0x0000000140A42E80
char* sub_0000000140A42E80(sub_0000000140A42E80_Object* pObject)
{
    return pObject->aField;
}
