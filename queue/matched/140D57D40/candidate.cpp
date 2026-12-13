// Accessor shape read from the disassembly.

struct sub_0000000140D57D40_Object
{
    char unk0x00[0xB0];
    char aField[1];    // +0xB0
};

// 0x0000000140D57D40
char* sub_0000000140D57D40(sub_0000000140D57D40_Object* pObject)
{
    return pObject->aField;
}
