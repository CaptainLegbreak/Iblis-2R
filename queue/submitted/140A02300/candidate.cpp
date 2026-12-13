// Accessor shape read from the disassembly.

struct sub_0000000140A02300_Object
{
    char unk0x00[0xE0];
    char aField[1];    // +0xE0
};

// 0x0000000140A02300
char* sub_0000000140A02300(sub_0000000140A02300_Object* pObject)
{
    return pObject->aField;
}
